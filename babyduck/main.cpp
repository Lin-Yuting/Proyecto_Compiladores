/* ============================================================
 * main.cpp — Programa principal del compilador de Baby_Duck
 *
 *   ./babyduck archivo.bd             análisis léxico, sintáctico y semántico
 *                                     (si es válido, despliega la fila de cuádruplos)
 *   ./babyduck --tokens archivo.bd    solo la lista de tokens
 *   ./babyduck --tablas archivo.bd    además imprime el Directorio de Funciones
 *                                     y las Tablas de Variables
 *   ./babyduck --cubo                 imprime el cubo semántico
 *   ./babyduck --memoria archivo.bd   además imprime las direcciones virtuales,
 *                                     la tabla de constantes y los recursos (ERA)
 *
 * Al terminar una compilación correcta se escribe el archivo OBJ
 * (archivo.bd -> archivo.obj) con lo que necesita la máquina virtual:
 * funciones (inicio, recursos del ERA, parámetros, dir_retorno),
 * constantes y cuádruplos. Se ejecuta aparte:  ./babyduck_vm archivo.obj
 *   ./babyduck --obj otro.obj archivo.bd   escribe el OBJ con otro nombre
 * ============================================================ */

#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>

#include "parser.hpp"
#include "semantica.hpp"
#include "cuadruplos.hpp"
#include "objeto.hpp"

extern FILE* yyin;

// Nombre del token tal como está en la lista de tokens
static const char* nombre_token(yy::parser::symbol_kind_type k)
{
  using S = yy::parser::symbol_kind;
#define T(x) case S::S_##x: return #x;
  switch (k) {
    T(PROGRAM) T(MAIN) T(END) T(VAR) T(INT) T(FLOAT) T(IF) T(ELSE)
    T(WHILE) T(DO) T(PRINT) T(READ) T(VOID) T(RETURN)
    T(ID) T(CTE_INT) T(CTE_FLOAT) T(CTE_STRING)
    T(ASSIGNEQUAL) T(ADD) T(MINUS) T(GREATERTHAN) T(LESSTHAN)
    T(NOEQUAL) T(MULTI) T(DIVISION)
    T(SEMICOLON) T(COLON) T(COMMA) T(LPARENTHESES) T(RPARENTHESES)
    T(LCURLYBRACKTS) T(RCURLYBRACKTS) T(LSQUAREBRACKTS) T(RSQUAREBRACKTS)
    default: return "?";
  }
#undef T
}

// Recorre la entrada e imprime cada token: línea:columna  TOKEN  lexema
static int muestra_tokens()
{
  using S = yy::parser::symbol_kind;
  try {
    for (;;) {
      yy::parser::symbol_type tok = yylex();
      S::symbol_kind_type k = tok.kind();
      if (k == S::S_YYEOF) break;

      std::printf("%3d:%-3d  %-15s", tok.location.begin.line,
                  tok.location.begin.column, nombre_token(k));
      if (k == S::S_ID || k == S::S_CTE_INT ||
          k == S::S_CTE_FLOAT || k == S::S_CTE_STRING)
        std::printf("  %s", tok.value.as<std::string>().c_str());
      std::printf("\n");
    }
  } catch (const yy::parser::syntax_error& e) {
    std::cerr << "Línea " << e.location.begin.line << ", columna "
              << e.location.begin.column << ": " << e.what() << '\n';
    return 1;
  }
  return 0;
}

// programa.bd -> programa.obj  (sin archivo de entrada: programa.obj)
static std::string nombre_obj_de(const char* fuente)
{
  if (!fuente) return "programa.obj";
  std::string n = fuente;
  std::size_t punto = n.rfind('.');
  if (punto != std::string::npos && n.find('/', punto) == std::string::npos) n.erase(punto);
  return n + ".obj";
}

int main(int argc, char** argv)
{
  bool solo_tokens = false;
  bool tablas = false;
  bool memoria = false;
  const char* archivo_obj = nullptr;
  const char* archivo = nullptr;

  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "--tokens") == 0) solo_tokens = true;
    else if (std::strcmp(argv[i], "--tablas") == 0) tablas = true;
    else if (std::strcmp(argv[i], "--memoria") == 0) memoria = true;
    else if (std::strcmp(argv[i], "--obj") == 0 && i + 1 < argc) archivo_obj = argv[++i];
    else if (std::strcmp(argv[i], "--cubo") == 0) {
      semantica::CuboSemantico::imprimir(std::cout);
      return 0;
    }
    else archivo = argv[i];
  }

  if (archivo) {
    yyin = std::fopen(archivo, "r");
    if (!yyin) { std::perror(archivo); return 1; }
  }

  if (solo_tokens) return muestra_tokens();

  semantica::Contexto sem;            // Directorio de Funciones + Tablas de Variables
  semantica::GeneradorCuadruplos gen(sem);   // Pilas + Fila de cuádruplos
  yy::parser parser(sem, gen);
  int resultado = parser.parse();     // 0 = sin errores
  if (resultado == 0) {
    std::cout << "Programa válido: análisis léxico, sintáctico y semántico correctos.\n";
    if (tablas) {
      std::cout << '\n';
      sem.dir_func.imprimir(std::cout);
    }
    if (memoria) {
      std::cout << '\n';
      gen.imprimir_memoria(std::cout);
    }
    std::cout << '\n';
    gen.imprimir(std::cout);          // contenido final de la fila de cuádruplos

    // Fin de la compilación: se escribe el OBJ para la máquina virtual
    std::string nombre_obj = archivo_obj ? archivo_obj : nombre_obj_de(archivo);
    std::ofstream salida(nombre_obj);
    if (!salida) { std::perror(nombre_obj.c_str()); return 1; }
    semantica::escribir_objeto(salida, semantica::construir_objeto(sem, gen));
    std::cout << "\nOBJ escrito en " << nombre_obj << '\n';
  }
  return resultado;
}
