# Análisis semántico de BabyDuck

Código: `semantica.hpp`, `semantica.cpp` y las acciones `NP(...)` de `parser.y`.

```
./babyduck --cubo                  imprime el cubo semántico
./babyduck --tablas programa.bd    analiza e imprime el Directorio de Funciones y las Tablas de Variables
```

## 1. Tabla de consideraciones semánticas (cubo semántico)

`CuboSemantico::resultado(izq, der, op)` regresa el tipo del resultado o `error`.
En `=`, **izq** es la variable destino y **der** el tipo de la expresión.

| izq | der | `+` | `-` | `*` | `/` | `>` | `<` | `!=` | `=` |
|---|---|---|---|---|---|---|---|---|---|
| int | int | int | int | int | float | bool | bool | bool | int |
| int | float | float | float | float | float | bool | bool | bool | error |
| int | bool | error | error | error | error | error | error | error | error |
| float | int | float | float | float | float | bool | bool | bool | float |
| float | float | float | float | float | float | bool | bool | bool | float |
| float | bool | error | error | error | error | error | error | error | error |
| bool | int | error | error | error | error | error | error | error | error |
| bool | float | error | error | error | error | error | error | error | error |
| bool | bool | error | error | error | error | error | error | error | error |

**Operador unario** (`<sum_sub_operator> <id_cte>`, por ejemplo `-num_a`, `+5`):

| Operando | `+x` / `-x` |
|---|---|
| int | int |
| float | float |
| bool | error |

**Consideraciones**

1. **Promoción:** si un operando es `float` y el otro `int`, el resultado es `float`.
2. **División:** `int / int` da `float`, para no truncar en silencio. Para división entera, cambia la `F` por `I` en la fila `int int`, columna `/` de `CUBO` en `semantica.cpp`.
3. **Relacionales** (`>`, `<`, `!=`): aceptan cualquier combinación de `int` y `float`, y dan `bool`.
4. **`bool`** es un tipo interno: no se puede declarar ni asignar, y no se puede usar como operando aritmético ni relacional. Solo sirve como condición de `if` y `while`.
5. **Asignación:** `float = int` se permite (se promueve). `int = float` es error, porque se perdería la parte decimal.
6. **`cte.string`** solo aparece en `print`, así que no forma parte del cubo.
7. Los operandos `void` (llamada a una función void dentro de una expresión) y `program` siempre dan `error`.

## 2. Estructuras de datos

### Directorio de Funciones — `DirectorioFunciones`

Una entrada por función, más una para el programa, que representa el ámbito global.

| Campo (`Funcion`) | Tipo C++ | Contenido |
|---|---|---|
| `nombre` | `std::string` | id de la función o del programa |
| `tipo` | `Tipo` | `void`, `int`, `float`, o `program` para el global |
| `parametros` | `std::vector<Tipo>` | firma: tipo de cada parámetro, en orden |
| `variables` | `TablaVariables` | parámetros y variables locales (en el programa, las globales) |
| `pos` | `Pos` | línea y columna donde se declaró |

### Tabla de Variables — `TablaVariables`

Una por ámbito: la global y una por cada función.

| Campo (`Variable`) | Tipo C++ | Contenido |
|---|---|---|
| `nombre` | `std::string` | id de la variable |
| `tipo` | `Tipo` | `int` o `float` |
| `parametro` | `bool` | `true` si se declaró en la lista de parámetros |
| `pos` | `Pos` | línea y columna donde se declaró |

Las dos estructuras usan un `std::unordered_map` (búsqueda por nombre en O(1)) y un `std::vector` con el orden de declaración, que se usa para imprimir y, más adelante, para el orden de los parámetros.

## 3. Puntos neurálgicos

`Contexto` guarda el Directorio, la **función actual** (en qué tabla se dan de alta las variables), el **tipo de retorno** leído y la lista de **ids pendientes**.

| NP | Dónde en la gramática | Qué hace | Validación |
|---|---|---|---|
| 1 | `programa: program id` **●** `; ...` | Crea el Directorio, da de alta el programa con tipo `program` y su tabla global, y lo hace función actual | — |
| 2 | `id: id` **●** `<more_id>` y `more_id: , id` **●** `<more_id>` | Guarda el id como pendiente (el tipo llega después) | — |
| 3 | `multi_var: <id> : <TYPE>` **●** `; ...` | Da de alta cada id pendiente con ese tipo en la tabla de la función actual | Variable doblemente declarada |
| 4 | `dec_funcs: void` **●** `<FUNCS>` y `dec_funcs: <TYPE>` **●** `<FUNCS>` | Guarda el tipo de retorno | — |
| 5 | `funcs: id` **●** `( <param> ) ...` | Da de alta la función con su tipo y una tabla nueva, y la hace función actual | Función doblemente declarada (o con el nombre del programa) |
| 6 | `param: id : <TYPE>` **●** `<multi_param>` | Da de alta el parámetro en la tabla local y agrega su tipo a la firma | Parámetro doblemente declarado |
| 7 | `funcs: ... ] ;` **●** `<DEC_FUNCS>` | Regresa al ámbito global. La tabla de la función se conserva | — |
| 8 | `programa: ... end` **●** | El Directorio y las tablas quedan completos | — |

Las variables locales de una función usan los mismos NP 2 y 3, porque `<DEC_VAR>` dentro de `<FUNCS>` se procesa con esa función como actual. `main` usa la tabla global, porque el NP 7 ya regresó al ámbito global.

Los NP van a la mitad de la regla y no al final. Así se ejecutan en el orden en que se lee el programa. Con recursión derecha (`<another_var>`, `<more_id>`, `<DEC_FUNCS>`), una acción al final de la regla se ejecutaría de la última declaración a la primera. Bison sigue reportando 0 conflictos con las acciones.

### Reglas de ámbito

- Una variable no puede repetirse dentro del mismo ámbito. Los parámetros y las variables locales de una función comparten ámbito.
- Una variable local puede llamarse igual que una global; dentro de la función se usa la local.
- Dos funciones distintas pueden tener variables locales con el mismo nombre.
- Una función no puede llamarse igual que otra función ni que el programa.

### Mensajes de error

Se reportan igual que los errores léxicos, con la posición del id repetido, y `babyduck` termina con código 1:

```
Línea 2, columna 19: error semántico: variable 'num_a' doblemente declarada en el ámbito global (ya estaba declarada en la línea 2)
Línea 3, columna 7: error semántico: variable 'x_1' doblemente declarada en la función f_1 (ya estaba declarada como parámetro en la línea 2)
Línea 2, columna 34: error semántico: parámetro 'x_1' doblemente declarado en la función f_1 (ya estaba declarado en la línea 2)
Línea 3, columna 5: error semántico: función 'f_1' doblemente declarada (ya estaba declarada en la línea 2)
Línea 2, columna 6: error semántico: función 'p_1' doblemente declarada: ese id es el nombre del programa
```

`Contexto::buscar_variable` (busca en la función actual y luego en la global) y `CuboSemantico::resultado` ya están listos para la siguiente etapa, la de expresiones.
