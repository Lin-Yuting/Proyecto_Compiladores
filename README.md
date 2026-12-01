# Proyecto_Compiladores

Este es un proyecto de compilador para el lenguaje BabyDuck en C++, usando Flex y Bison. El flujo explicado en 
palabras simples es: el compilador lee un programa `.bd`, revisa que no tenga errores léxicos, de sintaxis ni 
semánticos, genera los cuádruplos y al final los guarda en un archivo OBJ. Después, la máquina virtual, que es 
un programa aparte pero tmb de C++ en este caso, lee ese archivo OBJ y lo ejecuta.

---

## Índice

1. [Cómo correrlo](#cómo-correrlo)
2. [Arquitectura general](#arquitectura-general)
3. [Archivos del proyecto](#archivos-del-proyecto)
4. [Léxico](#1-léxico-lexerl)
5. [Sintaxis](#2-sintaxis-parsery)
6. [Semántica](#3-semántica-semanticahpp--semanticacpp)
7. [Memoria virtual](#4-memoria-virtual-memoriahpp--memoriacpp)
8. [Cuádruplos y puntos neurálgicos](#5-cuádruplos-y-puntos-neurálgicos-cuadruploshpp--cuadruploscpp)
9. [Archivo OBJ](#6-archivo-obj-objetocpp-y-cargadorcpp)
10. [Máquina virtual](#7-máquina-virtual-maquina_virtualcpp)
11. [Pruebas](#pruebas)
12. [Decisiones que tomé](#decisiones-que-tomé)

---

## Cómo correrlo

Para correr el proyecto se necesita `flex`, `bison` 3.8 o más nuevo, `g++` con C++17 y `make`. En
macOS el `bison` que viene con el sistema es muy viejo, así que en este caso lo instalé con Homebrew:

```bash
brew install bison flex
export PATH="$(brew --prefix bison)/bin:$PATH"
```

Una vez instalado, primero construimos los dos programas:

```bash
make                 # genera el compilador ./babyduck
make babyduck_vm     # genera la máquina virtual ./babyduck_vm
```

Después compilamos el programa y lo ejecutamos con la máquina virtual, aqui usamos el test_fibonacci como ejemplo:

```bash
./babyduck tests/test_fibonacci.bd                  # compila y escribe tests/test_fibonacci.obj
./babyduck_vm tests/test_fibonacci.obj              # lo ejecuta; el read espera que escribas un número
echo 10 | ./babyduck_vm tests/test_fibonacci.obj    # o le pasas el dato desde el comando
```

Además, agregué algunas opciones para poder ver qué pasa por dentro en cada etapa:

| Comando | Qué muestra |
|---|---|
| `./babyduck --tokens prog.bd` | solo la lista de tokens |
| `./babyduck --tablas prog.bd` | el Directorio de Funciones y las Tablas de Variables |
| `./babyduck --memoria prog.bd` | las direcciones virtuales, la tabla de constantes y lo que pide cada ERA |
| `./babyduck --cubo` | el cubo semántico |
| `./babyduck --obj otro.obj prog.bd` | escribe el OBJ con otro nombre |
| `./babyduck_vm --traza prog.obj` | cada ERA, PARAM, GOSUB, ENDFUNC y RETURN con su memoria |

Un punto importante que cabe mencionar es que, si solo se cambia un archivo `.hpp`, hay que usar
`make -B` o `make clean && make`, ya que la regla de `babyduck` solo depende de los `.cpp`.

---

## Arquitectura general

El proyecto está formado por dos programas que se comunican por medio de un archivo de texto, es decir,
el archivo OBJ:

```mermaid
flowchart LR
    A[programa.bd] --> B[lexer.l<br/>tokens]
    B --> C[parser.y<br/>gramática y NP]
    C --> D[semantica<br/>Directorio, tablas, cubo]
    C --> E[cuadruplos<br/>pilas y fila]
    D --> F[memoria<br/>direcciones virtuales]
    E --> F
    E --> G[objeto<br/>escribe el OBJ]
    G --> H[(programa.obj)]
    H --> I[cargador<br/>lee el OBJ]
    I --> J[maquina_virtual<br/>ejecuta]

    subgraph babyduck [Compilador: ./babyduck]
        B
        C
        D
        E
        F
        G
    end
    subgraph vm [Máquina virtual: ./babyduck_vm]
        I
        J
    end
```

En resumen, Flex parte el texto en tokens y Bison revisa que sigan la gramática. Mientras Bison va
leyendo, en puntos exactos de cada regla llama a los puntos neurálgicos, que son los que llenan el
Directorio de Funciones y las Tablas de Variables, piden las direcciones virtuales y generan los
cuádruplos. Al terminar se escribe el archivo OBJ, y la máquina virtual lo carga y lo ejecuta.

Mi compilador es de una sola pasada, es decir, no construye un árbol, sino que todo se hace mientras el
parser va leyendo el programa.

En cuanto a la máquina virtual, decidí hacerla como un programa aparte que lee un código objeto, en lugar
de ejecutar desde la memoria del mismo compilador, ya que de esta forma podía aprender más. Así, la
máquina virtual no incluye ningún archivo del compilador y solo conoce lo que viene en el OBJ.

---

## Archivos del proyecto

Estos son los archivos que escribí:

| Archivo | Programa | Para qué es |
|---|---|---|
| `lexer.l` | compilador | expresiones regulares y tokens |
| `parser.y` | compilador | gramática y dónde va cada punto neurálgico |
| `semantica.hpp/.cpp` | compilador | cubo semántico, Directorio de Funciones, Tablas de Variables, NP1–NP8 |
| `memoria.hpp/.cpp` | compilador | reparte las direcciones virtuales y guarda las constantes |
| `cuadruplos.hpp/.cpp` | compilador | pilas, fila de cuádruplos, NP9–NP42 |
| `objeto.hpp/.cpp` | compilador | arma y escribe el archivo OBJ |
| `main.cpp` | compilador | lee las opciones y une todo |
| `vm_main.cpp` | máquina virtual | abre el OBJ y maneja los códigos de salida |
| `cargador.cpp` | máquina virtual | lee y revisa el OBJ |
| `maquina_virtual.hpp/.cpp` | máquina virtual | memoria de ejecución y ciclo de ejecución |
| `run_tests.sh`, `run_tests_vm.sh` | pruebas | corren las pruebas y escriben el reporte |
| `Makefile` | — | cómo se construye todo |

Y estos son los que se generan solos, por lo que no se editan a mano:

| Archivo | Lo genera | A partir de |
|---|---|---|
| `parser.cpp`, `parser.hpp`, `location.hh` | Bison | `parser.y` |
| `lexer.cpp` | Flex | `lexer.l` |
| `babyduck`, `babyduck_vm` | g++ | los `.cpp` |
| `*.obj` | `./babyduck` | cada programa `.bd` |

Cabe mencionar que primero se corre Bison y después Flex, porque el lexer necesita `parser.hpp`, que es
donde están las funciones `make_PROGRAM`, `make_ID`, etc.

---

## 1. Léxico (`lexer.l`)

Empezamos con el léxico, donde se definen las expresiones regulares para los identificadores, las
constantes enteras y decimales, y las cadenas de texto:

```
id         = [A-Za-z][A-Za-z0-9]*( _[A-Za-z0-9]+ )*
cte_int    = [0-9]+
cte_float  = [0-9]+ \. [0-9]+
cte_string = "[^"\n]*"
```

En el caso del `id`, el `_` es opcional, pero después de cada `_` tiene que haber al menos una letra o un
dígito. Es decir, `num`, `num_1` y `a_b_c` son válidos, mientras que `num_`, `a__b` y `_abc` no lo son.

Además, el lenguaje tiene 14 palabras reservadas (`program main end var int float if else while do print
read void return`), 8 operadores (`= + - > < != * /`) y 9 delimitadores (`; : , ( ) { } [ ]`).

Para entender cómo Flex elige cada token, hay que tomar en cuenta dos reglas:

1. Gana el lexema más largo.
2. Si dos reglas empatan, gana la que está más arriba.

Por esta razón, las palabras reservadas van antes que `{ID}`. Por ejemplo, `if` se reconoce como palabra
reservada, pero `if_a` es un id porque es más largo. De la misma forma, la regla de error para ids mal
escritos no se roba los ids correctos: con `num_1` empata con `{ID}` y gana `{ID}` por estar más arriba,
mientras que con `num_` solo la regla de error alcanza a leer el `_`.

---

## 2. Sintaxis (`parser.y`)

Una vez definido el léxico, continuamos con la sintaxis. En este caso escribí la gramática casi igual que
la CFG, es decir, cada regla `<X> → ...` es una regla de Bison y cada ε se escribe como `%empty`. Bison
genera un parser LALR(1), y con `%expect 0` me aseguro de que la gramática no tenga ningún conflicto.

Pero al momento de pasar mis reglas gramaticales a Bison, me di cuenta de que tenía que cambiar algunas
cosas:

- `<more_print> → , <obj_to_print> <more_print>` era ambigua, ya que Bison reportaba 2 conflictos
  shift/reduce. Quitando el `<more_print>` del final quedan 0 conflictos.
- Los no terminales se escriben en minúsculas, porque `VAR`, `PRINT`, `READ` y `RETURN` ya son nombres
  de tokens y Bison no permite que un nombre sea las dos cosas.
- `<STATEMENT>` está factorizada con `<A_F>` y `<FACTOR>` con `<id_factor>`: después de leer un `id`, se
  decide si es una variable o una llamada según si sigue un `(`.

Además, la precedencia de los operadores no usa `%left`, sino que sale de la forma de la gramática
(`expresion → exp → termino → factor`).

---

## 3. Semántica (`semantica.hpp` / `semantica.cpp`)

Una vez finalizada la parte léxica y sintáctica, procedemos con la semántica. En esta etapa se revisa que
cada línea del programa tenga sentido dentro de su contexto. Para lograrlo, se implementan el cubo
semántico, el Directorio de Funciones y las Tablas de Variables.

![Directorio de Funciones, Tablas de Variables y cubo semántico](docs/img/estructuras_semantica.png)

**Cubo semántico.** El cubo indica el tipo del resultado para cada combinación de tipo izquierdo, tipo
derecho y operador. Lo representé como un arreglo tridimensional `CUBO[3][3][8]`, ya que sus dimensiones
siempre son las mismas y así se puede consultar directo por índice, en O(1). Algunas decisiones que tomé
en el cubo son:

- `int / int` da `float`, para no perder los decimales.
- `float = int` sí se permite, pero `int = float` es error.
- `bool` solo sale de `>`, `<` y `!=`. No se puede declarar y solo sirve como condición de `if` y `while`.
- No hay `==`, por lo que para comparar si dos valores son iguales se usa `!=` junto con `else`.

**Directorio de Funciones y Tablas de Variables.** Los dos se implementaron con una tabla hash
(`std::unordered_map`) donde la llave es el nombre, ya que la búsqueda por nombre es la operación más
frecuente. Además, cada uno usa un `std::vector` para guardar el orden de declaración, porque la tabla hash
no conserva el orden y este se necesita para los parámetros. El programa también tiene su entrada en el
directorio, y su tabla es la de las variables globales. En el caso de `main`, no tiene tabla propia, sino
que usa las variables globales.

Las reglas de ámbito que se manejan son las siguientes:

- Una variable no se puede repetir dentro del mismo ámbito. Los parámetros y las variables locales de una
  función comparten ámbito.
- Una variable local puede llamarse igual que una global; dentro de la función se usa la local.
- Una función no puede llamarse igual que otra función ni que el programa.

---

## 4. Memoria virtual (`memoria.hpp` / `memoria.cpp`)

En este caso, cada variable, temporal y constante recibe una dirección virtual. La memoria se divide en 4
segmentos, y cada segmento tiene 1,000 direcciones por tipo. La finalidad es que, con solo ver la
dirección, se sabe en qué segmento está el dato y de qué tipo es:

| Segmento | int | float | bool | string |
|---|---|---|---|---|
| Global | 1000–1999 | 2000–2999 | — | — |
| Local | 3000–3999 | 4000–4999 | — | — |
| Temporal | 5000–5999 | 6000–6999 | 7000–7999 | — |
| Constante | 8000–8999 | 9000–9999 | — | 10000–10999 |

La razón por la que lo organicé así es la siguiente:

- Las locales y las temporales van juntas (3000–7999) porque las dos viven y terminan con cada llamada a
  una función. Así, la máquina virtual decide en qué memoria buscar con solo dos comparaciones.
- Las direcciones empiezan en 1000 para no confundirse con otros números que también aparecen en los
  cuádruplos, como el `-1` de una casilla vacía, el destino de un GOTO, el número de parámetro de PARAM o
  el índice de la función en ERA.
- Las locales y temporales se reinician al empezar cada función y main, porque cada llamada tiene su
  propia memoria.
- Cada constante se guarda una sola vez. Por ejemplo, si `2` aparece cinco veces, las cinco usan la misma
  dirección.
- El valor de retorno de una función int o float se guarda en una dirección global, para que siga ahí
  cuando se libera la memoria de la función.

En caso de que un rango se llene, el compilador marca un error semántico, por ejemplo:
`se acabó la memoria local de tipo int (1000 direcciones)`.

---

## 5. Cuádruplos y puntos neurálgicos (`cuadruplos.hpp` / `cuadruplos.cpp`)

Para los cuádruplos, su formato es `(operador, operando izquierdo, operando derecho, resultado)`, donde
los operandos y el resultado son direcciones virtuales.

Para generarlos se usan cinco pilas y una fila:

| Estructura | Qué guarda |
|---|---|
| PilaO | la dirección de cada operando |
| PTipos | el tipo de cada operando |
| POper | los operadores pendientes y el fondo falso de los paréntesis |
| PSaltos | los saltos pendientes (GOTO a main, GOTOF, GOTO) y el regreso de cada while |
| Pila de llamadas | la función que se está llamando y cuántos argumentos lleva |
| Fila de cuádruplos (`std::vector`) | los cuádruplos en orden; se eligió vector en lugar de queue porque hay que rellenar los saltos por su número |

Mientras se lee una expresión, sus operandos y operadores se meten a las pilas. Cuando un operador ya
tiene sus dos operandos, se saca el operador, se sacan el operando derecho y el izquierdo, se consulta el
cubo, se pide un temporal nuevo, se agrega el cuádruplo y el temporal se mete a PilaO. En cuanto a la
precedencia, esta sale de cuándo se revisa la pila: después de cada factor se generan `*` y `/`, y después
de cada término se generan `+` y `-`. Por eso `a - b - c` da `(a - b) - c`.

**Puntos neurálgicos.** Una vez explicado cómo se forman los cuádruplos, avanzamos con los puntos
neurálgicos, que son los puntos de la gramática con una tarea específica. En total son 42, y van a la
mitad de las reglas y no al final, ya que la gramática usa recursión derecha y una acción al final se
ejecutaría de la última declaración a la primera.

- **NP1–NP8** crean el Directorio de Funciones y las Tablas de Variables.
- **NP9–NP25** traducen las expresiones, las asignaciones, `print` y `read`.
- **NP26–NP30** manejan el programa y las funciones (GOTO a main, END, inicio de función y ENDFUNC).
- **NP31–NP36** generan los saltos de `if`, `else` y `while`.
- **NP37–NP41** traducen las llamadas (ERA, PARAM, GOSUB y copiar el valor de retorno a un temporal).
- **NP42** genera el `return`.

Estos son los diagramas de las declaraciones con los puntos neurálgicos NP1–NP8:

![Diagramas de sintaxis con los puntos neurálgicos NP1–NP8](docs/img/diagramas_np.png)

Y así quedan los cuádruplos de un `if-else` y de un `while`:

```
if-else:   condición                       while:   inicio: condición
           GOTOF t, —, falso    (NP31)                      GOTOF t, —, fin      (NP35)
           estatuto verdadero                               estatuto
           GOTO  —, —, fin      (NP32)                      GOTO  —, —, inicio   (NP36)
   falso:  estatuto falso                           fin:
   fin:                         (NP33)
```

---

## 6. Archivo OBJ (`objeto.cpp` y `cargador.cpp`)

Cuando la compilación termina sin errores, `objeto.cpp` escribe el archivo OBJ. Este es un archivo de
texto, y las líneas que empiezan con `#` son comentarios:

```
BABYDUCK-OBJ 1
FUNCIONES n
nombre inicio var_int var_float temp_int temp_float temp_bool dir_retorno n_params p1 p2 ...
CONSTANTES n
dirección tipo valor
CUADRUPLOS n
código izq der res
FIN
```

Algunos puntos importantes del OBJ son:

- La función 0 siempre es el programa: sus variables son las globales y sus temporales son los de main.
- En ERA y GOSUB se guarda el índice de la función y no su nombre, para que la máquina virtual no tenga
  que buscar nombres.
- `cargador.cpp` revisa el encabezado, los conteos, que cada código exista (0 a 19) y el `FIN`. Si algo
  está mal, la máquina virtual no ejecuta y sale con código 1.

---

## 7. Máquina virtual (`maquina_virtual.cpp`)

Por último, la máquina virtual es la que ejecuta el programa a partir del archivo OBJ.

![Diagrama de la máquina virtual](docs/img/maquina_virtual.png)

La máquina virtual tiene las tres partes que vimos en clase:

- **Unidad de ejecución y control** (`ejecutar()`): repite cuatro pasos hasta llegar a END, es decir, lee
  el cuádruplo que marca el IP, pone siguiente = IP + 1, lo ejecuta y pasa al siguiente. Solo GOTO,
  GOTOF, GOSUB, ENDFUNC y RETURN cambian ese siguiente IP.
- **Gestor de memoria**: cada memoria es una tabla hash donde la llave es la dirección y el valor es el
  dato. La función `celda(dir)` elige la memoria según el rango de la dirección: `global_` (1000–2999),
  `activa_` (3000–7999, la de la función que corre) o `constantes_` (8000–10999).
- **Entrada/salida**: `READ` lee de la entrada y revisa que el dato sea del tipo correcto, mientras que
  `PRINT` imprime cada valor en su propia línea.

En el caso de una llamada a función, el proceso es el siguiente:

1. **ERA** crea la memoria de la función con los recursos que vienen en el OBJ y la mete a `nuevas_`.
2. **PARAM k** copia el argumento al parámetro k de esa memoria nueva.
3. **GOSUB** duerme la memoria activa en `dormidas_` (la pila de ejecución) junto con su regreso
   (IP + 1), y la memoria nueva pasa a ser la activa.
4. **RETURN** escribe el valor en la dirección de retorno, que es global, y después hace lo mismo que
   **ENDFUNC**: libera la memoria activa, despierta la del tope de `dormidas_` y regresa a su IP.

Si algo falla, como una división entre cero, un `read` con un dato inválido o sin datos, una dirección no
reservada o más de 10000 llamadas activas, la máquina muestra `Error de ejecución en el cuádruplo N: ...`
y sale con código 2. En cambio, si llega a END, sale con código 0.

---


## Pruebas

```bash
make test        # test plan del compilador → tests/resultados.md
make test-vm     # pruebas de ejecución     → tests_vm/resultados.md
```

Para las pruebas se diseñaron 62 casos (`tests/test_XX.bd`), los cuales cubren la estructura del
programa, los tipos y constantes, los ids, los estatutos, los errores comunes y el `return`. Cada caso
tiene su resultado esperado en `tests/esperados.txt`, que puede ser **Aceptado**, **Lexico**,
**Sintaxis** o **Semantica**. Como resultado final, los 62 casos pasaron.

---

## Decisiones que tomé

- **Flex + Bison** en lugar de ANTLR, porque la gramática se escribe casi igual que la CFG, no necesita
  librerías externas y Bison avisa si hay conflictos.
- **`int / int` da `float`**, para no perder los decimales sin avisar.
- **Código objeto separado**, es decir, la máquina virtual es otro programa y solo conoce el OBJ.
- **Valor de retorno en memoria global**, para que no se pierda cuando termina la función.
- **`return`**, que agregué después y tocó desde el lexer hasta la máquina virtual: un token nuevo, la
  regla `return_stmt`, NP42, el código 19 en el OBJ y su caso en la máquina virtual.

---

Finalmente, este proyecto me ayudó mucho a entender cómo cada etapa depende de la anterior: el léxico entrega los
tokens al parser, el parser llama a los puntos neurálgicos, estos llenan las tablas y generan los
cuádruplos, y al final la máquina virtual solo necesita el archivo OBJ para ejecutar el programa.