/* ============================================================
 * lexer.l — Analizador léxico de Baby_Duck (Flex, compilado como C++)
 *
 * Usa las expresiones regulares y la lista de tokens de la Tarea 0:
 *   18 palabras reservadas / id / constantes, 8 operadores, 9 delimitadores
 *   (return se agregó en la entrega del return)
 *
 * Generar:  flex -o lexer.cpp lexer.l
 * ============================================================ */

%{
#include <string>
#include "parser.hpp"

/* Cada vez que se reconoce un lexema, avanza la columna. */
#define YY_USER_ACTION  loc.columns(yyleng);
%}

%option noyywrap nounput noinput batch

/* ---------- 1. Expresiones regulares ---------- */
DIGITO      [0-9]
LETRA       [A-Za-z]

/* id → [A..Z,a..z][A..Z,a..z,0..9]* ( [_] [A..Z,a..z,0..9]+ )*
   El "_" es opcional, pero cada "_" debe ir seguido de al menos una letra
   o dígito: num, num_1 y a_b_c sí; num_, a__b y _abc no. */
ID          {LETRA}({LETRA}|{DIGITO})*(_({LETRA}|{DIGITO})+)*

CTE_INT     {DIGITO}+
CTE_FLOAT   {DIGITO}+\.{DIGITO}+
CTE_STRING  \"[^\"\n]*\"

%%

%{
  /* Se ejecuta al inicio de cada llamada a yylex(). */
  loc.step();
%}

 /* ---------- Espacios (se ignoran) ---------- */
[ \t\r]+        { loc.step(); }
\n+             { loc.lines(yyleng); loc.step(); }

 /* ---------- 2. Tokens: palabras reservadas ---------- */
 /* Las palabras reservadas siempre van ANTES de {ID}: ya que en lexemas de la misma longitud, gana la regla de más arriba. */
"program"       { return yy::parser::make_PROGRAM(loc); }
"main"          { return yy::parser::make_MAIN(loc); }
"end"           { return yy::parser::make_END(loc); }
"var"           { return yy::parser::make_VAR(loc); }
"int"           { return yy::parser::make_INT(loc); }
"float"         { return yy::parser::make_FLOAT(loc); }
"if"            { return yy::parser::make_IF(loc); }
"else"          { return yy::parser::make_ELSE(loc); }
"while"         { return yy::parser::make_WHILE(loc); }
"do"            { return yy::parser::make_DO(loc); }
"print"         { return yy::parser::make_PRINT(loc); }
"read"          { return yy::parser::make_READ(loc); }
"void"          { return yy::parser::make_VOID(loc); }
"return"        { return yy::parser::make_RETURN(loc); }   

 /* ---------- 2. Tokens: operadores ---------- */
"="             { return yy::parser::make_ASSIGNEQUAL(loc); }
"+"             { return yy::parser::make_ADD(loc); }
"-"             { return yy::parser::make_MINUS(loc); }
">"             { return yy::parser::make_GREATERTHAN(loc); }
"<"             { return yy::parser::make_LESSTHAN(loc); }
"!="            { return yy::parser::make_NOEQUAL(loc); }
"*"             { return yy::parser::make_MULTI(loc); }
"/"             { return yy::parser::make_DIVISION(loc); }

 /* ---------- 2. Tokens: delimitadores ---------- */
";"             { return yy::parser::make_SEMICOLON(loc); }
":"             { return yy::parser::make_COLON(loc); }
","             { return yy::parser::make_COMMA(loc); }
"("             { return yy::parser::make_LPARENTHESES(loc); }
")"             { return yy::parser::make_RPARENTHESES(loc); }
"{"             { return yy::parser::make_LCURLYBRACKTS(loc); }
"}"             { return yy::parser::make_RCURLYBRACKTS(loc); }
"["             { return yy::parser::make_LSQUAREBRACKTS(loc); }
"]"             { return yy::parser::make_RSQUAREBRACKTS(loc); }

 /* ---------- 2. Tokens: id y constantes ---------- */
{CTE_FLOAT}     { return yy::parser::make_CTE_FLOAT(yytext, loc); }
{CTE_INT}       { return yy::parser::make_CTE_INT(yytext, loc); }
{CTE_STRING}    { return yy::parser::make_CTE_STRING(yytext, loc); }
{ID}            { return yy::parser::make_ID(yytext, loc); }

 /* ---------- Errores léxicos ---------- */
 /* Una palabra que no es reservada ni cumple la regex de id (ej. "num_" o "a__b") se reporta incompleta. */
{LETRA}({LETRA}|{DIGITO}|_)*  { throw yy::parser::syntax_error(loc, std::string("error léxico: '") + yytext + "' no cumple la expresión regular de id"); }
\"[^\"\n]*      { throw yy::parser::syntax_error(loc, "error léxico: string sin cerrar"); }
.               { throw yy::parser::syntax_error(loc, std::string("error léxico: carácter inválido '") + yytext + "'"); }

 /* ---------- Fin del archivo: avisa al parser ---------- */
<<EOF>>         { return yy::parser::make_YYEOF(loc); }

%%

/* Posición actual (línea y columna) que comparten lexer y parser. */
yy::location loc;
