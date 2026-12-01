/* ============================================================
 * semantica.hpp — Análisis semántico de Baby_Duck
 *
 *   1. Cubo semántico (tabla de consideraciones semánticas)
 *   2. Tabla de Variables
 *   3. Directorio de Funciones
 *   4. Contexto: el estado que usan los puntos neurálgicos de parser.y
 *
 * Este no depende de Bison: los errores se lanzan como ErrorSemantico y liego
 * parser.y los convierte en errores con línea y columna.
 * ============================================================ */

#pragma once

#include <ostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

#include "memoria.hpp"   /* direcciones virtuales */

namespace semantica {

/* ---------------- Tipos ----------------
   Int, Float  los que se pueden declarar en BabyDuck.
   Bool        resultado interno de > < != (no se puede declarar).
   Void        función sin valor de retorno.
   Programa    la entrada del programa (ámbito global) en el Directorio.
   Error       combinación inválida en el cubo.                          */
enum class Tipo { Int, Float, Bool, Void, Programa, Error };

enum class Operador { Suma, Resta, Mult, Div, Mayor, Menor, Diferente, Asigna };

std::string nombre(Tipo t);
std::string simbolo(Operador op);

/* Posición en el archivo fuente, para los mensajes de error. */
struct Pos {
  int linea = 0;
  int columna = 0;
};

/* Error semántico con la posición del id que lo causó. */
class ErrorSemantico : public std::runtime_error {
public:
  ErrorSemantico(const std::string& msg, Pos p) : std::runtime_error(msg), pos(p) {}
  Pos pos;
};

/* ======================= 1. Cubo semántico =======================
   resultado(izq, der, op) regresa el tipo del resultado o Tipo::Error.
   En la asignación (=), izq es la variable destino y der la expresión. */
class CuboSemantico {
public:
  static Tipo resultado(Tipo izq, Tipo der, Operador op);
  static Tipo resultado_unario(Operador op, Tipo t);   /* +x  -x */
  static void imprimir(std::ostream& os);
};

/* ======================= 2. Tabla de Variables =======================
   Una por ámbito: la global (del programa) y una por cada función.   */
struct Variable {
  std::string nombre;
  Tipo tipo;
  bool parametro;    /* true si se declaró en la lista de parámetros */
  Pos pos;           /* dónde se declaró */
  int dir = -1;      /* dirección virtual (global o local) */
};

class TablaVariables {
public:
  bool agregar(const Variable& v);                       /* false si ya existe */
  const Variable* buscar(const std::string& nombre) const; /* nullptr si no está */
  std::vector<const Variable*> en_orden() const;         /* orden de declaración */
  int tamano() const { return static_cast<int>(orden_.size()); }

private:
  std::unordered_map<std::string, Variable> vars_;
  std::vector<std::string> orden_;
};

/* ======================= 3. Directorio de Funciones =======================
   Una entrada por función, más una para el programa (ámbito global).
   Cada entrada contiene su propia Tabla de Variables.                       */
struct Funcion {
  std::string nombre;
  Tipo tipo;                     /* Void, Int, Float, o Programa */
  std::vector<Tipo> parametros;  /* firma: tipos de los parámetros, en orden */
  TablaVariables variables;      /* parámetros + variables locales */
  Pos pos;
  int cuad_inicio = 0;           /* número del primer cuádruplo de su cuerpo (GOSUB) */
  int dir_retorno = -1;          /* int/float: dirección global donde deja su valor */
  Recursos variables_usadas;     /* para el ERA: locales (en el programa, globales) */
  Recursos temporales_usados;    /* para el ERA: temporales */
  bool tiene_return = false;     /* NP42 lo pone en true; NP30 lo revisa */
};

class DirectorioFunciones {
public:
  Funcion* agregar(const std::string& nombre, Tipo tipo, Pos pos); /* nullptr si ya existe */
  Funcion* buscar(const std::string& nombre);
  const Funcion* buscar(const std::string& nombre) const;
  std::vector<const Funcion*> en_orden() const;
  void imprimir(std::ostream& os) const;   /* directorio y todas las tablas */

private:
  std::unordered_map<std::string, Funcion> funcs_;
  std::vector<std::string> orden_;
};

/* ======================= 4. Contexto de los puntos neurálgicos =======================
   Cada método es un punto neurálgico; en parser.y se marca dónde se llama.  */
class Contexto {
public:
  DirectorioFunciones dir_func;
  MemoriaVirtual mem;            /* direcciones virtuales y tabla de constantes */

  static TipoDir tipo_dir(Tipo t);   /* int, float o bool para la memoria */
  /* Pide una dirección; si se acaba la memoria, lanza ErrorSemantico en p. */
  int direccion(Segmento s, Tipo t, Pos p);

  void np1_inicio_programa(const std::string& id, Pos p);   /* program id     */
  void np2_id_pendiente(const std::string& id, Pos p);      /* id , id ...    */
  void np3_alta_variables(Tipo tipo);                       /* ... : type     */
  void np4_tipo_retorno(Tipo tipo);                         /* void | type    */
  void np5_inicio_funcion(const std::string& id, Pos p);    /* ... id (       */
  void np6_alta_parametro(const std::string& id, Tipo tipo, Pos p); /* id : type */
  void np7_fin_funcion();                                   /* ] ;            */
  void np8_fin_programa();                                  /* end            */

  /* Para la etapa de expresiones: busca en la función actual y luego en la global. */
  const Variable* buscar_variable(const std::string& id) const;

  Funcion& global();
  Funcion& actual();

private:
  struct Pendiente {
    std::string id;
    Pos pos;
  };

  std::string ambito() const;   /* "el ámbito global" o "la función f_1" */

  std::string programa_;
  Funcion* actual_ = nullptr;
  Tipo tipo_retorno_ = Tipo::Void;
  std::vector<Pendiente> pendientes_;
};

} // namespace semantica
