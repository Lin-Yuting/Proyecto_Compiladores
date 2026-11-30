/* ============================================================
 * parser.y — Analizador sintáctico de Baby_Duck (Bison, C++)
 *
 * Es la CFG, regla por regla:
 *   <X> → a          se escribe   x : a
 *   <X> → ε          se escribe   x : %empty
 * Los no terminales van en minúsculas y sin acento (<EXPRESIÓN> → expresion)
 * porque <VAR>, <PRINT>, <READ> y <RETURN> se llaman igual que los tokens
 * VAR, PRINT, READ y RETURN, y Bison no permite que un símbolo sea token y
 * no terminal a la vez.
 *
 * Generar:  bison -o parser.cpp parser.y
 *           (produce parser.cpp, parser.hpp y location.hh)
 * ============================================================ */

%require "3.8"
%language "c++"
%header

%define api.token.constructor      /* el lexer usa yy::parser::make_X(...) */
%define api.value.type variant      /* valores con tipo real (std::string)  */
%define parse.assert
%define parse.error custom          /* mensajes de error propios, en español */
%locations                           /* línea y columna en los errores        */

%expect 0                            /* falla si aparece cualquier conflicto  */

%code top {
  /* El código que genera Bison declara yynerrs_ y no lo usa;
     clang (macOS) lo marca como advertencia. Se silencia solo aquí. */
  #pragma GCC diagnostic ignored "-Wunused-but-set-variable"
}

%code requires {
  #include <string>
  #include "semantica.hpp"
  #include "cuadruplos.hpp"
}

/* El main crea el contexto semántico y se lo pasa al parser:
   yy::parser parser(sem);   Así puede imprimir las tablas al final. */
%parse-param { semantica::Contexto& sem }

/* También le pasa el generador de cuádruplos (pilas y fila):
   yy::parser parser(sem, gen);   Así puede desplegar la fila al final. */
%parse-param { semantica::GeneradorCuadruplos& gen }

%code provides {
  /* Firma de yylex que usan el lexer y el main. */
  #define YY_DECL yy::parser::symbol_type yylex()
  YY_DECL;
  extern yy::location loc;
}

%code {
  #include <iostream>

  /* Posición de un símbolo (@n) para los mensajes de error semántico. */
  static semantica::Pos pos(const yy::location& l)
  {
    return { l.begin.line, l.begin.column };
  }

  /* Corre un punto neurálgico. Si lanza ErrorSemantico, lo convierte en un
     error de Bison con línea y columna, igual que los errores léxicos:
     se imprime con yy::parser::error y parse() regresa 1. */
  #define NP(llamada)                                                        \
    try { llamada; }                                                         \
    catch (const semantica::ErrorSemantico& e) {                             \
      yy::location l;                                                        \
      l.begin.line = l.end.line = e.pos.linea;                               \
      l.begin.column = l.end.column = e.pos.columna;                         \
      throw syntax_error(l, std::string("error semántico: ") + e.what());    \
    }
}

/* ---------------- 2. Lista de tokens ----------------
   El texto entre comillas es el lexema; aparece en los mensajes de error. */

/* Palabras reservadas */
%token PROGRAM "program"  MAIN "main"  END "end"  VAR "var"
%token INT "int"  FLOAT "float"  IF "if"  ELSE "else"
%token WHILE "while"  DO "do"  PRINT "print"  READ "read"  VOID "void"
%token RETURN "return"
%token <std::string> ID         "id"
%token <std::string> CTE_INT    "cte.int"
%token <std::string> CTE_FLOAT  "cte.float"
%token <std::string> CTE_STRING "cte.string"

/* Operadores */
%token ASSIGNEQUAL "="  ADD "+"  MINUS "-"  GREATERTHAN ">"
%token LESSTHAN "<"  NOEQUAL "!="  MULTI "*"  DIVISION "/"

/* Delimitadores */
%token SEMICOLON ";"  COLON ":"  COMMA ","
%token LPARENTHESES "("  RPARENTHESES ")"
%token LCURLYBRACKTS "{"  RCURLYBRACKTS "}"
%token LSQUAREBRACKTS "["  RSQUAREBRACKTS "]"

/* type regresa el tipo (int o float) para los puntos neurálgicos */
%type <semantica::Tipo> type

/* Los operadores regresan cuál son, para los puntos neurálgicos de cuádruplos;
   id_factor regresa true si es una llamada id( ... ); y false si es solo id. */
%type <semantica::Operador> sum_sub_operator multi_division_operator compare_operator
%type <bool> id_factor

%start programa

%%

/* ---------------- 3. Gramática ----------------
   Las acciones { NP(sem.npX_...) } son los puntos neurálgicos del
   análisis semántico (ver semantica.cpp y SEMANTICA.md). Van a la mitad
   de la regla para que se ejecuten en el orden en que se lee el programa.
   Las acciones { NP(gen.npX_...) } son NP9–NP42: llenan las pilas y la fila
   de cuádruplos (ver cuadruplos.cpp). */

/* <Programa> → program id ; <DEC_VAR> <DEC_FUNCS> main <BODY> end */
programa
  : PROGRAM ID                    { NP(sem.np1_inicio_programa($2, pos(@2)))
                                    NP(gen.np26_goto_main()) }
    SEMICOLON dec_var dec_funcs
    MAIN                          { NP(gen.np27_inicio_main()) }
    body
    END                           { NP(gen.np28_fin_programa())
                                    NP(sem.np8_fin_programa()) }
  ;

/* ---------- Variables ---------- */
dec_var
  : %empty
  | var
  ;

var
  : VAR multi_var
  ;

multi_var
  : id COLON type                 { NP(sem.np3_alta_variables($3)) }
    SEMICOLON another_var
  ;

another_var
  : %empty
  | multi_var
  ;

id
  : ID                            { NP(sem.np2_id_pendiente($1, pos(@1))) }
    more_id
  ;

more_id
  : %empty
  | COMMA ID                      { NP(sem.np2_id_pendiente($2, pos(@2))) }
    more_id
  ;

type
  : INT                           { $$ = semantica::Tipo::Int; }
  | FLOAT                         { $$ = semantica::Tipo::Float; }
  ;

body
  : LCURLYBRACKTS statements RCURLYBRACKTS
  ;

/* ---------- Funciones ---------- */
dec_funcs
  : %empty
  | VOID                          { NP(sem.np4_tipo_retorno(semantica::Tipo::Void)) }
    funcs
  | type                          { NP(sem.np4_tipo_retorno($1)) }
    funcs
  ;

funcs
  : ID                            { NP(sem.np5_inicio_funcion($1, pos(@1))) }
    LPARENTHESES param RPARENTHESES LSQUAREBRACKTS dec_var
                                  { NP(gen.np29_inicio_cuerpo()) }
    body
    RSQUAREBRACKTS                { NP(gen.np30_endfunc()) }
    SEMICOLON                     { NP(sem.np7_fin_funcion()) }
    dec_funcs
  ;

param
  : %empty
  | ID COLON type                 { NP(sem.np6_alta_parametro($1, $3, pos(@1))) }
    multi_param
  ;

multi_param
  : %empty
  | COMMA param
  ;

/* ---------- Estatutos ---------- */
statements
  : statement multi_statements
  ;

multi_statements
  : %empty
  | statements
  ;

statement
  : a_f
  | condition
  | cycle
  | print
  | read
  | return_stmt
  | LSQUAREBRACKTS statements RSQUAREBRACKTS
  ;

a_f
  : ID                            { NP(gen.np20_id_estatuto($1, pos(@1))) }
    assign_fcall
  ;

assign_fcall
  : ASSIGNEQUAL                   { NP(gen.np21_asignacion()) }
    expresion                     { NP(gen.np22_fin_asignacion()) }
    SEMICOLON
  | LPARENTHESES                  { NP(gen.np38_inicio_llamada()) }
    if_expresiones
    RPARENTHESES                  { NP(gen.np40_fin_llamada()) }
    SEMICOLON
  ;

condition
  : IF LPARENTHESES expresion
    RPARENTHESES                  { NP(gen.np31_gotof_if(pos(@3))) }
    statement else_statement      { NP(gen.np33_fin_if()) }
    SEMICOLON
  ;

else_statement
  : %empty
  | ELSE                          { NP(gen.np32_else()) }
    statement
  ;

cycle
  : WHILE                         { NP(gen.np34_inicio_while()) }
    LPARENTHESES expresion
    RPARENTHESES                  { NP(gen.np35_gotof_while(pos(@4))) }
    DO statement                  { NP(gen.np36_fin_while()) }
    SEMICOLON
  ;

/* <RETURN> → return <EXPRESIÓN> ;
   NP42 valida que esté dentro de una función int/float y que el tipo
   de la expresión se pueda regresar; genera (RETURN, resultado, —, dir_retorno). */
return_stmt
  : RETURN expresion              { NP(gen.np42_return(pos(@1))) }
    SEMICOLON
  ;

if_expresiones
  : %empty
  | expresiones
  ;

/* Argumentos de una llamada: cada uno genera su PARAM. */
expresiones
  : expresion                     { NP(gen.np39_parametro(pos(@1))) }
    multi_expresion
  ;

multi_expresion
  : %empty
  | COMMA expresiones
  ;

print
  : PRINT LPARENTHESES obj_to_print RPARENTHESES SEMICOLON
  ;

obj_to_print
  : print_item more_print
  ;

print_item
  : expresion                     { NP(gen.np23_print_expresion()) }
  | CTE_STRING                    { NP(gen.np24_print_letrero($1)) }
  ;

more_print
  : %empty
  | COMMA obj_to_print
  ;

read
  : READ LPARENTHESES ID          { NP(gen.np25_read($3, pos(@3))) }
    RPARENTHESES SEMICOLON
  ;

/* ---------- Expresiones ---------- */
expresion
  : exp compare_exp
  ;

compare_exp
  : %empty
  | compare_operator              { NP(gen.np16_relacional($1)) }
    exp                           { NP(gen.np17_fin_relacional(pos(@3))) }
  ;

compare_operator
  : GREATERTHAN                   { $$ = semantica::Operador::Mayor; }
  | LESSTHAN                      { $$ = semantica::Operador::Menor; }
  | NOEQUAL                       { $$ = semantica::Operador::Diferente; }
  ;

exp
  : termino                       { NP(gen.np15_fin_termino(pos(@1))) }
    more_termino
  ;

more_termino
  : %empty
  | sum_sub_operator              { NP(gen.np12_suma_resta($1)) }
    exp
  ;

sum_sub_operator
  : ADD                           { $$ = semantica::Operador::Suma; }
  | MINUS                         { $$ = semantica::Operador::Resta; }
  ;

termino
  : factor                        { NP(gen.np14_fin_factor(pos(@1))) }
    multi_factor
  ;

multi_factor
  : %empty
  | multi_division_operator       { NP(gen.np13_mult_div($1)) }
    termino
  ;

multi_division_operator
  : MULTI                         { $$ = semantica::Operador::Mult; }
  | DIVISION                      { $$ = semantica::Operador::Div; }
  ;

/* id solo es una variable (NP9); id( ... ); es una llamada (NP41). */
factor
  : LPARENTHESES                  { NP(gen.np18_abre_parentesis()) }
    expresion
    RPARENTHESES                  { NP(gen.np19_cierra_parentesis()) }
  | ID                            { NP(gen.np37_id_factor($1, pos(@1))) }
    id_factor                     { if ($3) { NP(gen.np41_resultado_llamada(pos(@1))) }
                                    else    { NP(gen.np9_operando_id($1, pos(@1))) } }
  | cte
  | sum_sub_operator id_cte       { NP(gen.np11_signo($1, pos(@2))) }
  ;

/* id solo es variable; id ( ... ) ; es llamada a función */
id_factor
  : LPARENTHESES                  { NP(gen.np38_inicio_llamada()) }
    if_expresiones
    RPARENTHESES                  { NP(gen.np40_fin_llamada()) }
    SEMICOLON                     { $$ = true; }
  | %empty                        { $$ = false; }
  ;

/* Operando con signo: NP9 si es id, NP10 (en cte) si es constante */
id_cte
  : ID                            { NP(gen.np9_operando_id($1, pos(@1))) }
  | cte
  ;

/* NP10 está aquí porque cte se usa en factor y en id_cte */
cte
  : CTE_INT                       { NP(gen.np10_operando_cte($1, semantica::Tipo::Int)) }
  | CTE_FLOAT                     { NP(gen.np10_operando_cte($1, semantica::Tipo::Float)) }
  ;

%%

/* ---------------- Reporte de errores ---------------- */

static void imprime_posicion(std::ostream& os, const yy::location& l)
{
  os << "Línea " << l.begin.line << ", columna " << l.begin.column;
}

/* Nombre legible de un token: palabras y símbolos entre comillas. */
static std::string nombre(yy::parser::symbol_kind_type k)
{
  using S = yy::parser::symbol_kind;
  switch (k) {
    case S::S_YYEOF:      return "fin de archivo";
    case S::S_ID:
    case S::S_CTE_INT:
    case S::S_CTE_FLOAT:
    case S::S_CTE_STRING: return yy::parser::symbol_name(k);
    default:              return std::string("'") + yy::parser::symbol_name(k) + "'";
  }
}

/* Errores léxicos (lanzados desde el lexer) y otros errores. */
void yy::parser::error(const location_type& l, const std::string& msg)
{
  imprime_posicion(std::cerr, l);
  std::cerr << ": " << msg << '\n';
}

/* Errores de sintaxis: "se encontró X, se esperaba Y". */
void yy::parser::report_syntax_error(const context& ctx) const
{
  imprime_posicion(std::cerr, ctx.location());
  std::cerr << ": error de sintaxis";

  if (!ctx.lookahead().empty())
    std::cerr << ", se encontró " << nombre(ctx.token());

  /* Si hay más de MAX tokens posibles, Bison no regresa ninguno.
     Con return, al inicio de un estatuto hay 7 (if while print read return id [). */
  enum { MAX = 8 };
  symbol_kind_type esperados[MAX];
  int n = ctx.expected_tokens(esperados, MAX);
  for (int i = 0; i < n; ++i)
    std::cerr << (i == 0 ? ", se esperaba " : " o ") << nombre(esperados[i]);

  std::cerr << '\n';
}
