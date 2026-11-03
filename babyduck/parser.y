/* ============================================================
 * parser.y — Analizador sintáctico de Baby_Duck (Bison, C++)
 *
 * Es la CFG de la Tarea 0, regla por regla:
 *   <X> → a          se escribe   x : a
 *   <X> → ε          se escribe   x : %empty
 * Los no terminales van en minúsculas y sin acento (<EXPRESIÓN> → expresion)
 * porque <VAR>, <PRINT> y <READ> se llaman igual que los tokens VAR, PRINT
 * y READ, y Bison no permite que un símbolo sea token y no terminal a la vez.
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
}

%code provides {
  /* Firma de yylex que usan el lexer y el main. */
  #define YY_DECL yy::parser::symbol_type yylex()
  YY_DECL;
  extern yy::location loc;
}

%code {
  #include <iostream>
}

/* ---------------- 2. Lista de tokens ----------------
   El texto entre comillas es el lexema; aparece en los mensajes de error. */

/* Palabras reservadas */
%token PROGRAM "program"  MAIN "main"  END "end"  VAR "var"
%token INT "int"  FLOAT "float"  IF "if"  ELSE "else"
%token WHILE "while"  DO "do"  PRINT "print"  READ "read"  VOID "void"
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

%start programa

%%

/* ---------------- 3. Gramática ---------------- */

/* <Programa> → program id ; <DEC_VAR> <DEC_FUNCS> main <BODY> end */
programa
  : PROGRAM ID SEMICOLON dec_var dec_funcs MAIN body END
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
  : id COLON type SEMICOLON another_var
  ;

another_var
  : %empty
  | multi_var
  ;

id
  : ID more_id
  ;

more_id
  : %empty
  | COMMA ID more_id
  ;

type
  : INT
  | FLOAT
  ;

body
  : LCURLYBRACKTS statements RCURLYBRACKTS
  ;

/* ---------- Funciones ---------- */
dec_funcs
  : %empty
  | VOID funcs
  | type funcs
  ;

funcs
  : ID LPARENTHESES param RPARENTHESES LSQUAREBRACKTS dec_var body RSQUAREBRACKTS SEMICOLON dec_funcs
  ;

param
  : %empty
  | ID COLON type multi_param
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

/* En las fotos  <STATEMENT> → <A_F>  aparece dos veces; aquí va una sola,
   porque una regla repetida es un conflicto reduce/reduce en Bison. */
statement
  : a_f
  | condition
  | cycle
  | print
  | read
  | LSQUAREBRACKTS statements RSQUAREBRACKTS
  ;

a_f
  : ID assign_fcall
  ;

assign_fcall
  : ASSIGNEQUAL expresion SEMICOLON
  | LPARENTHESES if_expresiones RPARENTHESES SEMICOLON
  ;

condition
  : IF LPARENTHESES expresion RPARENTHESES statement else_statement SEMICOLON
  ;

else_statement
  : %empty
  | ELSE statement
  ;

cycle
  : WHILE LPARENTHESES expresion RPARENTHESES DO statement SEMICOLON
  ;

if_expresiones
  : %empty
  | expresiones
  ;

expresiones
  : expresion multi_expresion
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
  : expresion
  | CTE_STRING
  ;

more_print
  : %empty
  | COMMA obj_to_print
  ;

read
  : READ LPARENTHESES ID RPARENTHESES SEMICOLON
  ;

/* ---------- Expresiones ---------- */
expresion
  : exp compare_exp
  ;

compare_exp
  : %empty
  | compare_operator exp
  ;

compare_operator
  : GREATERTHAN
  | LESSTHAN
  | NOEQUAL
  ;

exp
  : termino more_termino
  ;

more_termino
  : %empty
  | sum_sub_operator exp
  ;

sum_sub_operator
  : ADD
  | MINUS
  ;

termino
  : factor multi_factor
  ;

multi_factor
  : %empty
  | multi_division_operator termino
  ;

multi_division_operator
  : MULTI
  | DIVISION
  ;

factor
  : LPARENTHESES expresion RPARENTHESES
  | ID id_factor
  | cte
  | sum_sub_operator id_cte
  ;

id_factor
  : LPARENTHESES if_expresiones RPARENTHESES SEMICOLON
  | %empty
  ;

id_cte
  : ID
  | cte
  ;

cte
  : CTE_INT
  | CTE_FLOAT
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

  enum { MAX = 8 };
  symbol_kind_type esperados[MAX];
  int n = ctx.expected_tokens(esperados, MAX);
  for (int i = 0; i < n; ++i)
    std::cerr << (i == 0 ? ", se esperaba " : " o ") << nombre(esperados[i]);

  std::cerr << '\n';
}
