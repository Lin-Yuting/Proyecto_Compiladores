# Entrega: estatuto return

El profesor pidió agregar `return` al lenguaje, según el diagrama nuevo:

```
<STATEMENT> → ... | <Return>
<Return>    → return <EXPRESIÓN> ;
```

Antes, una función `int` o `float` regresaba su valor asignándolo a su propio nombre (`fib_n = val_n;`). Ahora el valor se regresa con `return`. Además, `return` **sale de la función en ese momento**, aunque esté dentro de un `if` o de un `while`.

## 1. Léxico

**Lista de tokens, palabras reservadas:** se agrega una.

| Token | Lexema |
|---|---|
| RETURN | return |

En `lexer.l` la regla `"return"` va junto con las demás palabras reservadas, **antes** de `{ID}`. Flex elige el lexema más largo y, si empatan, la regla de más arriba; por eso `return` es palabra reservada y `return_1` sigue siendo un id.

```
"return"        { return yy::parser::make_RETURN(loc); }
```

## 2. Sintaxis

**Reglas gramaticales (CFG):**

```
<STATEMENT> → <RETURN>
<RETURN>    → return <EXPRESIÓN> ;
```

**En `parser.y`:** se declara el token y se agrega la regla. El no terminal se llama `return_stmt` (en minúsculas y con otro nombre), por la misma razón que `var`, `print` y `read`: Bison no permite que `RETURN` sea token y no terminal a la vez.

```
%token RETURN "return"

statement
  : a_f | condition | cycle | print | read
  | return_stmt
  | LSQUAREBRACKTS statements RSQUAREBRACKTS
  ;

return_stmt
  : RETURN expresion              { NP(gen.np42_return(pos(@1))) }
    SEMICOLON
  ;
```

Bison sigue generando el parser con **0 conflictos** (`%expect 0`), porque `return` es un token nuevo que solo inicia esta alternativa.

**Mensajes de error de sintaxis:** al inicio de un estatuto ahora hay 7 tokens posibles (`if while print read return id [`). Bison no lista ninguno si hay más de `MAX`, así que `MAX` pasó de 6 a 8 en `report_syntax_error`. El mensaje queda así:

```
error de sintaxis, se encontró '/', se esperaba 'if' o 'while' o 'print' o 'read' o 'return' o id o '['
```

## 3. Puntos neurálgicos

| NP | Diagrama y lugar | Acción | Validación |
|---|---|---|---|
| **42 (nuevo)** | RETURN, después de EXPRESIÓN (antes del `;`) | Saca el resultado y su tipo de PilaO/PTipos y genera `(RETURN, resultado, —, dir_retorno)`. Marca la función con `tiene_return = true` | 1) Que esté dentro de una función, no en main. 2) Que la función no sea void. 3) Que `cubo(tipo de la función, tipo del resultado, =)` no sea error |
| **5 (cambia)** | FUNCS, después del id | Igual que antes. La función empieza con `tiene_return = false`. La `dir_retorno` global ahora la escribe el `return` | Función doblemente declarada |
| **21 (cambia)** | ASSIGN, después de `=` | Mete la dirección y el tipo del destino y el `=` a las pilas. **Ya no** acepta el nombre de una función como destino | Variable no declarada; *nuevo:* asignar al nombre de una función es error (*"'f' es una función: su valor se regresa con return, no con ="*) |
| **30 (cambia)** | FUNCS, después de `]` | Genera `(ENDFUNC, —, —, —)`. Se sigue generando porque las funciones void, y los caminos que no pasan por un return, terminan con él | *Nuevo:* una función int o float debe tener al menos un return |

Los demás NP no cambian:
- **NP31–36 (if/while):** el return sale de la función, así que no deja nada pendiente en PSaltos.
- **NP41:** después del GOSUB sigue copiando `dir_retorno` a un temporal.

## 4. Estructuras

**Campo nuevo en la entrada del Directorio de Funciones (`Funcion`):**

| Campo | Tipo C++ | Contenido |
|---|---|---|
| `tiene_return` | `bool` | `true` si el cuerpo tiene al menos un return. Lo pone NP42 y lo revisa NP30 |

`dir_retorno` no cambia: sigue siendo una dirección **global**, para que el valor siga ahí cuando se libera la memoria de la función.

## 5. Cuádruplo RETURN

| Operador | Izquierdo | Derecho | Resultado | Ejemplo |
|---|---|---|---|---|
| RETURN | valor | — | dir_retorno | `(RETURN, t6, —, 1002)` |

**Código de operación** (se agrega a la tabla de códigos):

| Código | Operador | izq, der, res | Qué hace la máquina virtual |
|---|---|---|---|
| 19 | RETURN | a, —, r | `r = a` (convierte int a float si r es float). Luego hace lo mismo que ENDFUNC: libera la memoria activa, despierta la memoria dormida del tope e IP = su regreso |

En el OBJ, RETURN ya trae direcciones (el valor y `dir_retorno`), así que `construir_objeto` no lo cambia. `cargar_obj` ahora acepta los códigos 0 a 19.

**if/else con return**, por ejemplo en `fib_n`:

```
      condición
      GOTOF  t, —, falso      NP31
      RETURN val_n, —, ret    NP42: sale de la función
      GOTO   —, —, fin        NP32 (nunca se ejecuta: el RETURN ya salió)
falso:
      ...
      RETURN t6, —, ret       NP42
fin:  ENDFUNC                 NP30
```

El `GOTO` después de un RETURN lo genera NP32 de todas formas. No estorba: solo nunca se ejecuta.

## 6. Máquina virtual

En el ciclo de ejecución se agrega un caso:

```
RETURN : asignar(celda(q.res), celda(q.izq))   // valor -> dir_retorno (global)
         siguiente = salir_de_funcion()          // igual que ENDFUNC
ENDFUNC: siguiente = salir_de_funcion()
```

`salir_de_funcion()` es el código que antes estaba dentro de ENDFUNC: libera la memoria activa, despierta la del tope de `dormidas_` y regresa su cuádruplo de regreso. Ahora lo usan ENDFUNC y RETURN.

**Fila nueva en la tabla de la llamada:**

| Cuádruplo | Memoria activa | Memorias nuevas | Pila de ejecución (dormidas) |
|---|---|---|---|
| RETURN | escribe el valor en dir_retorno (global); se libera y vuelve la memoria del tope | sin cambio | sale el tope (se despierta) e IP = su regreso |

Con `--traza`, RETURN muestra el valor que regresa y la memoria que libera.

## 7. Errores semánticos nuevos

| Error | Ejemplo | NP | Mensaje |
|---|---|---|---|
| return en main | `return num_a;` en main | 42 | return solo se usa dentro de una función, no en main |
| return en función void | `void say_hello() [ { return 1; } ];` | 42 | la función 'say_hello' es void: no puede regresar un valor |
| Tipo de retorno incompatible | `return val_n / 2;` en función int (int / int da float) | 42 | la función 'mitad_n' es de tipo int y no puede regresar float |
| Función sin return | función int sin ningún return | 30 | la función 'doble_n' es de tipo int y no tiene return |
| Asignar al nombre de la función | `doble_n = val_n * 2;` | 21 | 'doble_n' es una función: su valor se regresa con return, no con = |

Un `return` int en una función float sí se permite: el cubo deja hacer `float = int`.

## 8. Test plan

**Casos nuevos:**

| Caso | Qué prueba | Esperado | Resultado |
|---|---|---|---|
| test_52 | Función int que regresa una expresión y se usa dentro de otra expresión | Aceptado | Pasa |
| test_53 | return dentro de un while y un if (sale antes), y return int en una función float | Aceptado | Pasa |
| test_54 | return en main | Semántica | Pasa |
| test_55 | return con valor en una función void | Semántica | Pasa |
| test_56 | return float (int / int) en una función int | Semántica | Pasa |
| test_57 | Función int sin ningún return | Semántica | Pasa |
| test_58 | Asignar al nombre de la función (la forma de antes) | Semántica | Pasa |
| test_59 | return sin expresión (`return;`) | Sintaxis | Pasa |
| test_60 | return sin `;` al final | Sintaxis | Pasa |
| test_61 | return usado como id | Sintaxis | Pasa |

**Casos que cambiaron.** Usaban funciones int o float sin regresar valor, o la forma de antes:
- **test_04:** se agregó `return val_a + val_b;` a `suma_ab` y `return res_x;` a `mitad_x`.
- **test_37 y test_49:** se agregó `return val_a + val_b;` a `suma_ab`.
- **test_fibonacci:** `fib_n = ...` cambió a `return ...`.

**Resultado:** 62 de 62 casos pasan.

**En la máquina virtual:**
- Fibonacci con entrada 10 imprime `0 1 1 2 3 5 8 13 21 34`.
- test_52 imprime `14`.
- test_53 imprime `4.5`: el return sale del while cuando `cont_i` vale 3.

## 9. Prueba completa: Fibonacci con return

```
program prueba_fib;
var cnt_n, num_i : int;
int fib_n(val_n : int) [
  {
    if (val_n < 2)
      return val_n;
    else
      return fib_n(val_n - 1); + fib_n(val_n - 2); ;
    ;
  }
];
main {
  print("Serie de Fibonacci");
  read(cnt_n);
  num_i = 0;
  while (num_i < cnt_n) do [
    print(fib_n(num_i););
    num_i = num_i + 1;
  ] ;
}
end
```

**Fila de cuádruplos** (salida de `./babyduck`):

```
#    operador izq        der        res        (con nombres)
1    GOTO     —          —          19         (GOTO, —, —, 19)
2    <        3000       8000       7000       (<, val_n, 2, t1)
3    GOTOF    7000       —          6          (GOTOF, t1, —, 6)
4    RETURN   3000       —          1002       (RETURN, val_n, —, fib_n)
5    GOTO     —          —          18         (GOTO, —, —, 18)
6    ERA      —          —          fib_n      (ERA, —, —, fib_n)
7    -        3000       8001       5000       (-, val_n, 1, t2)
8    PARAM    5000       —          1          (PARAM, t2, —, par1)
9    GOSUB    fib_n      —          2          (GOSUB, fib_n, —, 2)
10   =        1002       —          5001       (=, fib_n, —, t3)
11   ERA      —          —          fib_n      (ERA, —, —, fib_n)
12   -        3000       8000       5002       (-, val_n, 2, t4)
13   PARAM    5002       —          1          (PARAM, t4, —, par1)
14   GOSUB    fib_n      —          2          (GOSUB, fib_n, —, 2)
15   =        1002       —          5003       (=, fib_n, —, t5)
16   +        5001       5003       5004       (+, t3, t5, t6)
17   RETURN   5004       —          1002       (RETURN, t6, —, fib_n)
18   ENDFUNC  —          —          —          (ENDFUNC, —, —, —)
19   PRINT    —          —          10000      (PRINT, —, —, "Serie de Fibonacci")
20   READ     —          —          1000       (READ, —, —, cnt_n)
21   =        8002       —          1001       (=, 0, —, num_i)
22   <        1001       1000       7000       (<, num_i, cnt_n, t7)
23   GOTOF    7000       —          32         (GOTOF, t7, —, 32)
24   ERA      —          —          fib_n      (ERA, —, —, fib_n)
25   PARAM    1001       —          1          (PARAM, num_i, —, par1)
26   GOSUB    fib_n      —          2          (GOSUB, fib_n, —, 2)
27   =        1002       —          5000       (=, fib_n, —, t8)
28   PRINT    —          —          5000       (PRINT, —, —, t8)
29   +        1001       8001       5001       (+, num_i, 1, t9)
30   =        5001       —          1001       (=, t9, —, num_i)
31   GOTO     —          —          22         (GOTO, —, —, 22)
32   END      —          —          —          (END, —, —, —)
```

**OBJ:**

```
BABYDUCK-OBJ 1
FUNCIONES 2
prueba_fib 0 3 0 2 0 1 -1 0
fib_n 2 1 0 5 0 1 1002 1 3000
CONSTANTES 4
8000 int 2
8001 int 1
10000 string "Serie de Fibonacci"
8002 int 0
CUADRUPLOS 32
12 -1 -1 19
5 3000 8000 7000
13 7000 -1 6
19 3000 -1 1002
12 -1 -1 18
14 -1 -1 1
1 3000 8001 5000
15 5000 -1 1
16 1 -1 2
7 1002 -1 5001
14 -1 -1 1
1 3000 8000 5002
15 5002 -1 1
16 1 -1 2
7 1002 -1 5003
0 5001 5003 5004
19 5004 -1 1002
17 -1 -1 -1
9 -1 -1 10000
10 -1 -1 1000
7 8002 -1 1001
5 1001 1000 7000
13 7000 -1 32
14 -1 -1 1
15 1001 -1 1
16 1 -1 2
7 1002 -1 5000
9 -1 -1 5000
0 1001 8001 5001
7 5001 -1 1001
12 -1 -1 22
18 -1 -1 -1
FIN
```

**Ejecución** (`echo 10 | ./babyduck_vm prueba_fib.obj`):

```
Serie de Fibonacci
0
1
1
2
3
5
8
13
21
34
```

## 10. Archivos que cambiaron

| Archivo | Cambio |
|---|---|
| `lexer.l` | Regla `"return"` antes de `{ID}` |
| `parser.y` | `%token RETURN`, `return_stmt` en `statement`, regla `return_stmt` con NP42, `MAX = 8` |
| `semantica.hpp` | Campo `tiene_return` en `Funcion` |
| `semantica.cpp` | Comentario de NP5 (la `dir_retorno` la escribe el return) |
| `cuadruplos.hpp` | Operador `Return` (código 19) y `np42_return` |
| `cuadruplos.cpp` | NP42 nuevo; NP21 y NP30 cambian; `simbolo` de RETURN |
| `objeto.cpp` | Comentario de códigos con `19 RETURN` |
| `main.cpp` | `RETURN` en la lista de `--tokens` |
| `maquina_virtual.hpp/.cpp` | Código `RETURN`, `salir_de_funcion()` compartido con ENDFUNC |
| `cargador.cpp` | Acepta códigos hasta RETURN (19) |
| `tests/` | test_04, test_37, test_49 y test_fibonacci actualizados; test_52 a test_61 nuevos |
