# Resultados del test plan de BabyDuck

Ejecución: 2026-11-29. **51 de 51 casos pasan** (0 fallan).

## Resumen

| Caso | Qué prueba | Esperado | Obtenido | Resultado |
|---|---|---|---|---|
| **A. Estructura y bloques opcionales** | | | | |
| test_01 | Estructura: programa mínimo, sin VARS ni funciones | Aceptado | Aceptado | **PASA** |
| test_02 | Estructura: solo VARS, sin funciones | Aceptado | Aceptado | **PASA** |
| test_03 | Estructura: solo una función void sin parámetros ni VARS locales | Aceptado | Aceptado | **PASA** |
| test_04 | Estructura: todos los bloques opcionales (VARS, funciones void/int/float, parámetros, VARS locales) | Aceptado | Aceptado | **PASA** |
| test_05 | Estructura: varias líneas en VARS y varios ids por línea | Aceptado | Aceptado | **PASA** |
| test_06 | Estructura: VARS después de las funciones (orden incorrecto) | Sintaxis | Sintaxis | **PASA** |
| test_07 | Estructura: falta end al final | Sintaxis | Sintaxis | **PASA** |
| test_08 | Estructura: archivo vacío | Sintaxis | Sintaxis | **PASA** |
| test_09 | Estructura: función sin los corchetes [ ] | Sintaxis | Sintaxis | **PASA** |
| test_10 | Estructura: main con cuerpo vacío (*) STATEMENTS pide al menos un estatuto | Sintaxis | Sintaxis | **PASA** |
| **B. Tipos y constantes** | | | | |
| test_11 | Tipos: variables int con cte.int | Aceptado | Aceptado | **PASA** |
| test_12 | Tipos: variables float con cte.float | Aceptado | Aceptado | **PASA** |
| test_13 | Tipos: cte.string en print (normal, vacío, con símbolos, varios) | Aceptado | Aceptado | **PASA** |
| test_14 | Tipos: print mezclando string, int, float y expresiones | Aceptado | Aceptado | **PASA** |
| test_15 | Constantes: con signo + y - (int y float) | Aceptado | Aceptado | **PASA** |
| test_16 | Constantes: float sin decimales (3.) | Lexico | Lexico | **PASA** |
| test_17 | Constantes: float sin parte entera (.5) | Lexico | Lexico | **PASA** |
| test_18 | Constantes: float con dos puntos (3.14.15) | Lexico | Lexico | **PASA** |
| test_19 | Constantes: separador de miles (1,000) | Sintaxis | Sintaxis | **PASA** |
| test_20 | Constantes: doble signo (--5) | Sintaxis | Sintaxis | **PASA** |
| test_21 | Constantes: signo antes de paréntesis -(5), la gramática solo permite signo antes de id o cte | Sintaxis | Sintaxis | **PASA** |
| test_22 | String: sin comilla de cierre | Lexico | Lexico | **PASA** |
| test_23 | String: con comillas simples | Lexico | Lexico | **PASA** |
| test_24 | String: partido en dos líneas | Lexico | Lexico | **PASA** |
| test_25 | String: asignar cte.string a una variable (solo se permite en print) | Sintaxis | Sintaxis | **PASA** |
| test_26 | Tipos: tipo string en VARS, no existe (*) con id sin "_" sería Sintaxis | Lexico | Lexico | **PASA** |
| **C. Identificadores** | | | | |
| test_27 | Ids: válidos con un "_", mayúsculas, dígitos y prefijo de palabra reservada | Aceptado | Aceptado | **PASA** |
| test_28 | Ids: sin "_" (*) con la regex actual es error | Lexico | Lexico | **PASA** |
| test_29 | Ids: con dos "_" (*) con la regex actual es error | Lexico | Lexico | **PASA** |
| test_30 | Ids: empieza con "_" | Lexico | Lexico | **PASA** |
| test_31 | Ids: termina con "_" | Lexico | Lexico | **PASA** |
| test_32 | Ids: empieza con dígito (1_abc) | Sintaxis | Sintaxis | **PASA** |
| test_33 | Ids: palabra reservada como id | Sintaxis | Sintaxis | **PASA** |
| **D. Estatutos, expresiones y errores** | | | | |
| test_34 | Estatutos: if, if-else y else con bloque [ ] | Aceptado | Aceptado | **PASA** |
| test_35 | Estatutos: while con un estatuto y con bloque [ ] | Aceptado | Aceptado | **PASA** |
| test_36 | Estatutos: read y los tres comparadores > < != | Aceptado | Aceptado | **PASA** |
| test_37 | Estatutos: llamada dentro de una expresión, con el ";" de F_CALL más el de la asignación | Aceptado | Aceptado | **PASA** |
| test_38 | Estatutos: bloques [ ] anidados y paréntesis en expresiones | Aceptado | Aceptado | **PASA** |
| test_39 | Funciones: coma al final de los parámetros (*) tu gramática lo permite | Aceptado | Aceptado | **PASA** |
| test_40 | Errores: falta ";" al final de una asignación | Sintaxis | Sintaxis | **PASA** |
| test_41 | Errores: operador == no existe | Sintaxis | Sintaxis | **PASA** |
| test_42 | Errores: operador >= no existe | Sintaxis | Sintaxis | **PASA** |
| test_43 | Errores: "!" solo, sin "=" | Lexico | Lexico | **PASA** |
| test_44 | Errores: comparación encadenada (a > b > c) | Sintaxis | Sintaxis | **PASA** |
| test_45 | Errores: while sin do | Sintaxis | Sintaxis | **PASA** |
| test_46 | Errores: print vacío | Sintaxis | Sintaxis | **PASA** |
| test_47 | Errores: read con una constante | Sintaxis | Sintaxis | **PASA** |
| test_48 | Errores: llamada con coma al final de los argumentos | Sintaxis | Sintaxis | **PASA** |
| test_49 | Errores: llamada dentro de expresión sin el ";" extra (*) así lo pide el diagrama de F_CALL | Sintaxis | Sintaxis | **PASA** |
| test_50 | Errores: comentarios con // no existen en el lenguaje | Sintaxis | Sintaxis | **PASA** |
| **Prueba completa** | | | | |
| test_fibonacci | Fibonacci: read, while, if/else y función recursiva | Aceptado | Aceptado | **PASA** |

## Programas de prueba

### A. Estructura y bloques opcionales

#### test_01: Estructura: programa mínimo, sin VARS ni funciones

Programa `tests/test_01.bd`:

```
program test_01;
main {
  print("hello");
}
end
```

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`

#### test_02: Estructura: solo VARS, sin funciones

Programa `tests/test_02.bd`:

```
program test_02;
var
  num_a : int;
main {
  num_a = 1;
  print("hello", num_a);
}
end
```

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`

#### test_03: Estructura: solo una función void sin parámetros ni VARS locales

Programa `tests/test_03.bd`:

```
program test_03;
void say_hello() [
  {
    print("hello");
  }
];
main {
  say_hello();
}
end
```

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`

#### test_04: Estructura: todos los bloques opcionales (VARS, funciones void/int/float, parámetros, VARS locales)

Programa `tests/test_04.bd`:

```
program test_04;
var
  num_a, num_b : int;
  num_x : float;
void say_hello(veces_n : int) [
  var cont_i : int;
  {
    cont_i = 0;
    while (cont_i < veces_n) do [ print("hello"); cont_i = cont_i + 1; ] ;
  }
];
int suma_ab(val_a : int, val_b : int) [
  {
    print("hello", val_a + val_b);
  }
];
float mitad_x(val_x : float) [
  var res_x : float;
  {
    res_x = val_x / 2.0;
    print("hello", res_x);
  }
];
main {
  num_a = 3;
  num_b = 4;
  num_x = 7.5;
  say_hello(num_a);
  suma_ab(num_a, num_b);
  mitad_x(num_x);
}
end
```

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`

#### test_05: Estructura: varias líneas en VARS y varios ids por línea

Programa `tests/test_05.bd`:

```
program test_05;
var
  num_a, num_b, num_c : int;
  val_x, val_y : float;
  otro_n : int;
main {
  print("hello");
}
end
```

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`

#### test_06: Estructura: VARS después de las funciones (orden incorrecto)

Programa `tests/test_06.bd`:

```
program test_06;
void say_hello() [
  { print("hello"); }
];
var num_a : int;
main {
  print("hello");
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 5, columna 1: error de sintaxis, se encontró 'var', se esperaba 'main'`

#### test_07: Estructura: falta end al final

Programa `tests/test_07.bd`:

```
program test_07;
main {
  print("hello");
}
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 5, columna 1: error de sintaxis, se encontró fin de archivo, se esperaba 'end'`

#### test_08: Estructura: archivo vacío

Programa `tests/test_08.bd`:

```
(archivo vacío)
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 1, columna 1: error de sintaxis, se encontró fin de archivo, se esperaba 'program'`

#### test_09: Estructura: función sin los corchetes [ ]

Programa `tests/test_09.bd`:

```
program test_09;
void say_hello() {
  print("hello");
};
main {
  say_hello();
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 2, columna 18: error de sintaxis, se encontró '{', se esperaba '['`

#### test_10: Estructura: main con cuerpo vacío (*) STATEMENTS pide al menos un estatuto

Programa `tests/test_10.bd`:

```
program test_10;
main {
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 3, columna 1: error de sintaxis, se encontró '}', se esperaba 'if' o 'while' o 'print' o 'read' o id o '['`

### B. Tipos y constantes

#### test_11: Tipos: variables int con cte.int

Programa `tests/test_11.bd`:

```
program test_11;
var num_a, num_b : int;
main {
  num_a = 0;
  num_b = 12345;
  num_a = num_b + 7;
  print("hello", num_a, num_b);
}
end
```

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`

#### test_12: Tipos: variables float con cte.float

Programa `tests/test_12.bd`:

```
program test_12;
var val_x, val_y : float;
main {
  val_x = 3.14;
  val_y = 0.5;
  val_x = val_y * 100.0;
  print("hello", val_x, val_y);
}
end
```

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`

#### test_13: Tipos: cte.string en print (normal, vacío, con símbolos, varios)

Programa `tests/test_13.bd`:

```
program test_13;
main {
  print("hello");
  print("");
  print("hello world 123 !#$%&/()=?");
  print("hello", "hello");
}
end
```

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`

#### test_14: Tipos: print mezclando string, int, float y expresiones

Programa `tests/test_14.bd`:

```
program test_14;
var num_a : int;
    val_x : float;
main {
  num_a = 2;
  val_x = 1.5;
  print("hello", num_a, val_x, num_a + val_x, 5, 2.5, "hello");
}
end
```

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`

#### test_15: Constantes: con signo + y - (int y float)

Programa `tests/test_15.bd`:

```
program test_15;
var num_a : int;
    val_x : float;
main {
  num_a = -7;
  num_a = +3;
  val_x = -2.75;
  val_x = num_a * -1.5;
  num_a = 4 - -num_a;
  print("hello", -1, +2.5);
}
end
```

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`

#### test_16: Constantes: float sin decimales (3.)

Programa `tests/test_16.bd`:

```
program test_16;
var val_x : float;
main {
  val_x = 3.;
}
end
```

- **Esperado:** Lexico · **Obtenido:** Lexico · **Resultado: PASA**
- **Salida de babyduck:** `Línea 4, columna 12: error léxico: carácter inválido '.'`

#### test_17: Constantes: float sin parte entera (.5)

Programa `tests/test_17.bd`:

```
program test_17;
var val_x : float;
main {
  val_x = .5;
}
end
```

- **Esperado:** Lexico · **Obtenido:** Lexico · **Resultado: PASA**
- **Salida de babyduck:** `Línea 4, columna 11: error léxico: carácter inválido '.'`

#### test_18: Constantes: float con dos puntos (3.14.15)

Programa `tests/test_18.bd`:

```
program test_18;
var val_x : float;
main {
  val_x = 3.14.15;
}
end
```

- **Esperado:** Lexico · **Obtenido:** Lexico · **Resultado: PASA**
- **Salida de babyduck:** `Línea 4, columna 15: error léxico: carácter inválido '.'`

#### test_19: Constantes: separador de miles (1,000)

Programa `tests/test_19.bd`:

```
program test_19;
var num_a : int;
main {
  num_a = 1,000;
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 4, columna 12: error de sintaxis, se encontró ',', se esperaba ';'`

#### test_20: Constantes: doble signo (--5)

Programa `tests/test_20.bd`:

```
program test_20;
var num_a : int;
main {
  num_a = --5;
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 4, columna 12: error de sintaxis, se encontró '-', se esperaba id o cte.int o cte.float`

#### test_21: Constantes: signo antes de paréntesis -(5), la gramática solo permite signo antes de id o cte

Programa `tests/test_21.bd`:

```
program test_21;
var num_a : int;
main {
  num_a = -(5);
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 4, columna 12: error de sintaxis, se encontró '(', se esperaba id o cte.int o cte.float`

#### test_22: String: sin comilla de cierre

Programa `tests/test_22.bd`:

```
program test_22;
main {
  print("hello);
}
end
```

- **Esperado:** Lexico · **Obtenido:** Lexico · **Resultado: PASA**
- **Salida de babyduck:** `Línea 3, columna 9: error léxico: string sin cerrar`

#### test_23: String: con comillas simples

Programa `tests/test_23.bd`:

```
program test_23;
main {
  print('hello');
}
end
```

- **Esperado:** Lexico · **Obtenido:** Lexico · **Resultado: PASA**
- **Salida de babyduck:** `Línea 3, columna 9: error léxico: carácter inválido '''`

#### test_24: String: partido en dos líneas

Programa `tests/test_24.bd`:

```
program test_24;
main {
  print("hello
hello");
}
end
```

- **Esperado:** Lexico · **Obtenido:** Lexico · **Resultado: PASA**
- **Salida de babyduck:** `Línea 3, columna 9: error léxico: string sin cerrar`

#### test_25: String: asignar cte.string a una variable (solo se permite en print)

Programa `tests/test_25.bd`:

```
program test_25;
var num_a : int;
main {
  num_a = "hello";
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 4, columna 11: error de sintaxis, se encontró cte.string, se esperaba id o cte.int o cte.float o '+' o '-' o '('`

#### test_26: Tipos: tipo string en VARS, no existe (*) con id sin "_" sería Sintaxis

Programa `tests/test_26.bd`:

```
program test_26;
var txt_s : string;
main {
  print("hello");
}
end
```

- **Esperado:** Lexico · **Obtenido:** Lexico · **Resultado: PASA**
- **Salida de babyduck:** `Línea 2, columna 13: error léxico: 'string' no cumple la expresión regular de id`

### C. Identificadores

#### test_27: Ids: válidos con un "_", mayúsculas, dígitos y prefijo de palabra reservada

Programa `tests/test_27.bd`:

```
program test_27;
var a_1, Var_X, x9_y9, ab12_3 : int;
    program_1, end_x, if_a : float;
main {
  a_1 = 1;
  print("hello", Var_X, x9_y9, ab12_3, program_1, end_x, if_a);
}
end
```

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`

#### test_28: Ids: sin "_" (*) con la regex actual es error

Programa `tests/test_28.bd`:

```
program test_28;
var contador : int;
main {
  print("hello");
}
end
```

- **Esperado:** Lexico · **Obtenido:** Lexico · **Resultado: PASA**
- **Salida de babyduck:** `Línea 2, columna 5: error léxico: 'contador' no cumple la expresión regular de id`

#### test_29: Ids: con dos "_" (*) con la regex actual es error

Programa `tests/test_29.bd`:

```
program test_29;
var a_b_c : int;
main {
  print("hello");
}
end
```

- **Esperado:** Lexico · **Obtenido:** Lexico · **Resultado: PASA**
- **Salida de babyduck:** `Línea 2, columna 5: error léxico: 'a_b_c' no cumple la expresión regular de id`

#### test_30: Ids: empieza con "_"

Programa `tests/test_30.bd`:

```
program test_30;
var _abc : int;
main {
  print("hello");
}
end
```

- **Esperado:** Lexico · **Obtenido:** Lexico · **Resultado: PASA**
- **Salida de babyduck:** `Línea 2, columna 5: error léxico: carácter inválido '_'`

#### test_31: Ids: termina con "_"

Programa `tests/test_31.bd`:

```
program test_31;
var abc_ : int;
main {
  print("hello");
}
end
```

- **Esperado:** Lexico · **Obtenido:** Lexico · **Resultado: PASA**
- **Salida de babyduck:** `Línea 2, columna 5: error léxico: 'abc_' no cumple la expresión regular de id`

#### test_32: Ids: empieza con dígito (1_abc)

Programa `tests/test_32.bd`:

```
program test_32;
var 1_abc : int;
main {
  print("hello");
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 2, columna 5: error de sintaxis, se encontró cte.int, se esperaba id`

#### test_33: Ids: palabra reservada como id

Programa `tests/test_33.bd`:

```
program test_33;
var if : int;
main {
  print("hello");
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 2, columna 5: error de sintaxis, se encontró 'if', se esperaba id`

### D. Estatutos, expresiones y errores

#### test_34: Estatutos: if, if-else y else con bloque [ ]

Programa `tests/test_34.bd`:

```
program test_34;
var num_a : int;
main {
  num_a = 5;
  if (num_a > 0) print("hello"); ;
  if (num_a < 0) print("hello"); else print("hello"); ;
  if (num_a != 0) [ print("hello"); num_a = 0; ] else [ print("hello"); ] ;
}
end
```

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`

#### test_35: Estatutos: while con un estatuto y con bloque [ ]

Programa `tests/test_35.bd`:

```
program test_35;
var cont_i : int;
main {
  cont_i = 0;
  while (cont_i < 3) do cont_i = cont_i + 1; ;
  while (cont_i > 0) do [ print("hello"); cont_i = cont_i - 1; ] ;
}
end
```

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`

#### test_36: Estatutos: read y los tres comparadores > < !=

Programa `tests/test_36.bd`:

```
program test_36;
var num_a, num_b : int;
main {
  read(num_a);
  read(num_b);
  if (num_a + 1 > num_b * 2) print("hello"); ;
  if (num_a < num_b) print("hello"); ;
  if (num_a != num_b) print("hello"); ;
}
end
```

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`

#### test_37: Estatutos: llamada dentro de una expresión, con el ";" de F_CALL más el de la asignación

Programa `tests/test_37.bd`:

```
program test_37;
var num_a : int;
int suma_ab(val_a : int, val_b : int) [
  { print("hello", val_a + val_b); }
];
main {
  num_a = suma_ab(1, 2); ;
  num_a = suma_ab(num_a, 3); * 2;
}
end
```

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`

#### test_38: Estatutos: bloques [ ] anidados y paréntesis en expresiones

Programa `tests/test_38.bd`:

```
program test_38;
var num_a : float;
main {
  num_a = (1 + 2) * (3 - 4) / 5;
  [ print("hello"); [ num_a = ((num_a)); ] ]
}
end
```

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`

#### test_39: Funciones: coma al final de los parámetros (*) tu gramática lo permite

Programa `tests/test_39.bd`:

```
program test_39;
void say_hello(num_a : int, ) [
  { print("hello"); }
];
main {
  say_hello(1);
}
end
```

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`

#### test_40: Errores: falta ";" al final de una asignación

Programa `tests/test_40.bd`:

```
program test_40;
var num_a : int;
main {
  num_a = 5
  print("hello");
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 5, columna 3: error de sintaxis, se encontró 'print', se esperaba ';'`

#### test_41: Errores: operador == no existe

Programa `tests/test_41.bd`:

```
program test_41;
var num_a : int;
main {
  if (num_a == 5) print("hello"); ;
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 4, columna 13: error de sintaxis, se encontró '=', se esperaba ')'`

#### test_42: Errores: operador >= no existe

Programa `tests/test_42.bd`:

```
program test_42;
var num_a : int;
main {
  if (num_a >= 5) print("hello"); ;
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 4, columna 14: error de sintaxis, se encontró '=', se esperaba id o cte.int o cte.float o '+' o '-' o '('`

#### test_43: Errores: "!" solo, sin "="

Programa `tests/test_43.bd`:

```
program test_43;
var num_a : int;
main {
  if (num_a ! 5) print("hello"); ;
}
end
```

- **Esperado:** Lexico · **Obtenido:** Lexico · **Resultado: PASA**
- **Salida de babyduck:** `Línea 4, columna 13: error léxico: carácter inválido '!'`

#### test_44: Errores: comparación encadenada (a > b > c)

Programa `tests/test_44.bd`:

```
program test_44;
var num_a : int;
main {
  if (num_a > 1 > 2) print("hello"); ;
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 4, columna 17: error de sintaxis, se encontró '>', se esperaba ')'`

#### test_45: Errores: while sin do

Programa `tests/test_45.bd`:

```
program test_45;
var num_a : int;
main {
  while (num_a < 3) num_a = num_a + 1; ;
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 4, columna 21: error de sintaxis, se encontró id, se esperaba 'do'`

#### test_46: Errores: print vacío

Programa `tests/test_46.bd`:

```
program test_46;
main {
  print();
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 3, columna 9: error de sintaxis, se encontró ')'`

#### test_47: Errores: read con una constante

Programa `tests/test_47.bd`:

```
program test_47;
main {
  read(5);
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 3, columna 8: error de sintaxis, se encontró cte.int, se esperaba id`

#### test_48: Errores: llamada con coma al final de los argumentos

Programa `tests/test_48.bd`:

```
program test_48;
void say_hello(num_a : int) [
  { print("hello"); }
];
main {
  say_hello(1, );
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 6, columna 16: error de sintaxis, se encontró ')', se esperaba id o cte.int o cte.float o '+' o '-' o '('`

#### test_49: Errores: llamada dentro de expresión sin el ";" extra (*) así lo pide el diagrama de F_CALL

Programa `tests/test_49.bd`:

```
program test_49;
var num_a : int;
int suma_ab(val_a : int, val_b : int) [
  { print("hello", val_a + val_b); }
];
main {
  num_a = suma_ab(1, 2);
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 8, columna 1: error de sintaxis, se encontró '}', se esperaba ';'`

#### test_50: Errores: comentarios con // no existen en el lenguaje

Programa `tests/test_50.bd`:

```
program test_50;
main {
  // hello
  print("hello");
}
end
```

- **Esperado:** Sintaxis · **Obtenido:** Sintaxis · **Resultado: PASA**
- **Salida de babyduck:** `Línea 3, columna 3: error de sintaxis, se encontró '/', se esperaba 'if' o 'while' o 'print' o 'read' o id o '['`

### Prueba completa

#### test_fibonacci: Fibonacci: read, while, if/else y función recursiva

Programa `tests/test_fibonacci.bd`:

```
program prueba_fib;
var cnt_n, num_i : int;
int fib_n(val_n : int) [
  {
    if (val_n < 2)
      fib_n = val_n;
    else
      fib_n = fib_n(val_n - 1); + fib_n(val_n - 2); ;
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

- **Esperado:** Aceptado · **Obtenido:** Aceptado · **Resultado: PASA**
- **Salida de babyduck:** `Programa válido: análisis léxico, sintáctico y semántico correctos.`
