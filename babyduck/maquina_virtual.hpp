/* ============================================================
 * maquina_virtual.hpp — Máquina virtual de BabyDuck (programa aparte)
 *
 * La máquina virtual NO usa nada del compilador: no incluye sus
 * archivos ni se compila con ellos. Lo único que conoce es el archivo
 * OBJ que deja el compilador al terminar:
 *   - las funciones: dónde empieza cada una, cuánta memoria pide su
 *     ERA, la dirección de cada parámetro y su dir_retorno
 *   - la tabla de constantes
 *   - los cuádruplos, con direcciones virtuales
 *
 * Memoria de ejecución: cada memoria es un diccionario
 *     llave = dirección virtual  ->  valor
 *
 *   global_      1000–2999   globales y valores de retorno (dir_retorno)
 *   constantes_  8000–10999  tabla de constantes del OBJ
 *   activa_      3000–7999   locales y temporales de la función que corre
 *   nuevas_      pila de memorias creadas por ERA (esperan su GOSUB)
 *   dormidas_    pila de ejecución: memorias dormidas por un GOSUB,
 *                cada una con su cuádruplo de regreso; ENDFUNC y RETURN
 *                despiertan la del tope
 * ============================================================ */

#pragma once

#include <iosfwd>
#include <stack>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

namespace vm {

/* ---------------- Lo que trae el OBJ ---------------- */

/* Código de operación: el número es el que viene en el OBJ. */
enum Codigo {
  SUMA = 0, RESTA, MULT, DIV, MAYOR, MENOR, DIFERENTE, ASIGNA,
  NEG, PRINT, READ, FONDO_FALSO, GOTO, GOTOF, ERA, PARAM, GOSUB, ENDFUNC, END,
  RETURN        /* 19: copia el valor a dir_retorno y sale de la función */
};

struct Cuadruplo {
  int op;
  int izq, der, res;      /* direcciones virtuales; -1 = vacío */
};

/* Cuántas direcciones de cada tipo pide una memoria (ERA). */
struct Recursos {
  int ints = 0, floats = 0, bools = 0;
};

struct Funcion {
  std::string nombre;
  int inicio = 0;               /* primer cuádruplo de su cuerpo */
  Recursos variables;           /* locales (en el programa: las globales) */
  Recursos temporales;
  int dir_retorno = -1;         /* dirección global donde deja su valor; -1 si es void */
  std::vector<int> parametros;  /* dirección local de cada parámetro, en orden */
};

struct Constante {
  int dir;
  std::string tipo;             /* int, float o string */
  std::string valor;
};

/* Todo el OBJ. funciones[0] es el programa (globales y temporales de main). */
struct Programa {
  std::vector<Funcion> funciones;
  std::vector<Constante> constantes;
  std::vector<Cuadruplo> cuadruplos;
};

/* Lee el OBJ (cargador.cpp). Lanza std::runtime_error si no es válido. */
Programa cargar_obj(std::istream& is);

/* ---------------- Memoria de ejecución ---------------- */

/* Mapa de direcciones: el mismo que usa el compilador. */
constexpr int GLOBAL_INT = 1000, GLOBAL_FLOAT = 2000;
constexpr int LOCAL_INT = 3000, LOCAL_FLOAT = 4000;
constexpr int TEMP_INT = 5000, TEMP_FLOAT = 6000, TEMP_BOOL = 7000;
constexpr int CONST_INT = 8000, CONST_FLOAT = 9000, CONST_STRING = 10000, FIN_MAPA = 11000;

/* Un valor guardado. Su tipo viaja con él (int, float, bool o letrero). */
using Valor = std::variant<int, double, bool, std::string>;

/* Una memoria: diccionario  dirección virtual -> valor. */
using Memoria = std::unordered_map<int, Valor>;

/* Memoria creada por ERA que todavía no corre. */
struct MemoriaNueva {
  Memoria memoria;
  int funcion;                  /* índice en Programa::funciones */
};

/* Memoria que se durmió en un GOSUB. ENDFUNC o RETURN la despierta. */
struct MemoriaDormida {
  Memoria memoria;              /* locales y temporales de quien llamó */
  int funcion;
  int regreso;                  /* cuádruplo al que se regresa (IP + 1 del GOSUB) */
};

class ErrorEjecucion : public std::runtime_error {
public:
  ErrorEjecucion(const std::string& msg, int cuadruplo)
    : std::runtime_error(msg), cuadruplo(cuadruplo) {}
  int cuadruplo;
};

class MaquinaVirtual {
public:
  static constexpr int MAX_LLAMADAS = 10000;   /* tamaño máximo de la pila de ejecución */

  /* traza: si no es nulo, ahí se escribe cada ERA, PARAM, GOSUB, RETURN y ENDFUNC. */
  MaquinaVirtual(const Programa& prog, std::istream& entrada, std::ostream& salida,
                 std::ostream* traza = nullptr);

  /* Ejecuta desde el cuádruplo 1 hasta END. Lanza ErrorEjecucion. */
  void ejecutar();

private:
  /* ---- Gestor de memoria ---- */
  Memoria crear_memoria(const Recursos& locales, const Recursos& temporales) const;
  Valor& celda(int dir, Memoria& local);          /* dirección -> su valor */
  Valor& celda(int dir) { return celda(dir, activa_); }

  /* ENDFUNC y RETURN: libera la memoria activa, despierta la del tope de
     dormidas_ y regresa el cuádruplo al que hay que volver. */
  int salir_de_funcion(const char* codigo);

  /* ---- Operaciones ---- */
  double numero(const Valor& v) const;
  int entero(const Valor& v) const;
  void asignar(Valor& destino, const Valor& origen) const;
  void operar(const Cuadruplo& q);
  void imprimir(const Valor& v);
  void leer(Valor& destino);

  /* ---- Traza ---- */
  std::string texto(const Valor& v) const;
  std::string texto(const Memoria& m) const;
  const std::string& nombre(int funcion) const { return prog_.funciones.at(funcion).nombre; }

  [[noreturn]] void error(const std::string& msg) const;

  const Programa& prog_;
  std::istream& entrada_;
  std::ostream& salida_;
  std::ostream* traza_;

  Memoria global_;                       /* memoria global */
  Memoria constantes_;                   /* memoria de constantes */
  Memoria activa_;                       /* memoria local de la función que corre */
  int funcion_activa_ = 0;
  std::stack<MemoriaNueva> nuevas_;      /* creadas por ERA */
  std::stack<MemoriaDormida> dormidas_;  /* pila de ejecución */
  int ip_ = 1;                           /* apuntador al cuádruplo actual */
};

} // namespace vm
