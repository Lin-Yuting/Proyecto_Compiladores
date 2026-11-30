/* ============================================================
 * cuadruplos.hpp — Generación de cuádruplos de Baby_Duck
 *
 *   PilaO     operandos: dirección virtual (y nombre, para la fila legible)
 *   PTipos    tipo de cada operando de PilaO
 *   POper     operadores pendientes y el fondo falso
 *   PSaltos   cuádruplos con salto pendiente (GOTOF/GOTO) y regresos de while
 *   PLlamadas función que se está llamando y cuántos argumentos lleva
 *   Fila      cuádruplos en el orden en que se generan
 *
 * Los métodos npX_... son los puntos neurálgicos NP9–NP42.
 * Usa el Contexto semántico para buscar variables, funciones y direcciones.
 * ============================================================ */

#pragma once

#include <initializer_list>
#include <ostream>
#include <stack>
#include <string>
#include <vector>

#include "semantica.hpp"

namespace semantica {

/* Operadores de los cuádruplos. Los 8 primeros son los mismos del cubo
   (semantica::Operador, en el mismo orden). FondoFalso solo va en POper.
   El número de cada uno es su código en el OBJ (Return = 19). */
enum class OpCuadruplo { Suma, Resta, Mult, Div, Mayor, Menor, Diferente, Asigna,
                         Neg, Print, Read, FondoFalso,
                         Goto, GotoF, Era, Param, Gosub, EndFunc, End,
                         Return };

OpCuadruplo a_cuadruplo(Operador op);   /* + - * / > < != =  del cubo a cuádruplo */
Operador a_cubo(OpCuadruplo op);        /* solo para los 8 primeros               */
std::string simbolo(OpCuadruplo op);

/* (operador, izquierdo, derecho, resultado) con direcciones virtuales.
   -1 = vacío. En GOTO/GOTOF/GOSUB el resultado es un número de cuádruplo
   y en PARAM es el número de parámetro. Los n... son los nombres, solo
   para imprimir la fila legible. */
struct Cuadruplo {
  OpCuadruplo op;
  int izq = -1;
  int der = -1;
  int res = -1;
  std::string nizq, nder, nres;
};

class GeneradorCuadruplos {
public:
  explicit GeneradorCuadruplos(Contexto& sem) : sem_(sem) {}

  /* ---------- Expresiones (NP9–NP19) ---------- */
  void np9_operando_id(const std::string& id, Pos p);         /* id en FACTOR          */
  void np10_operando_cte(const std::string& valor, Tipo tipo); /* CTE en FACTOR         */
  void np11_signo(Operador signo, Pos p);                      /* +x  -x                */
  void np12_suma_resta(Operador op);                           /* + -   a POper         */
  void np13_mult_div(Operador op);                             /* * /   a POper         */
  void np14_fin_factor(Pos p);                                 /* genera * /            */
  void np15_fin_termino(Pos p);                                /* genera + -            */
  void np16_relacional(Operador op);                           /* > < != a POper        */
  void np17_fin_relacional(Pos p);                             /* genera > < !=         */
  void np18_abre_parentesis();                                 /* ( : fondo falso       */
  void np19_cierra_parentesis();                               /* ) : quita fondo falso */

  /* ---------- Estatutos lineales (NP20–NP25) ---------- */
  void np20_id_estatuto(const std::string& id, Pos p);         /* id de ASSIGN          */
  void np21_asignacion();                                      /* =                     */
  void np22_fin_asignacion();                                  /* genera =              */
  void np23_print_expresion();                                 /* genera PRINT          */
  void np24_print_letrero(const std::string& texto);           /* genera PRINT          */
  void np25_read(const std::string& id, Pos p);                /* genera READ           */

  /* ---------- Programa y funciones (NP26–NP30) ---------- */
  void np26_goto_main();                                       /* GOTO main pendiente   */
  void np27_inicio_main();                                     /* rellena GOTO main     */
  void np28_fin_programa();                                    /* genera END            */
  void np29_inicio_cuerpo();                                   /* inicio de la función  */
  void np30_endfunc();                                         /* valida return; ENDFUNC */

  /* ---------- Condicionales y ciclos (NP31–NP36) ---------- */
  void np31_gotof_if(Pos p);                                   /* if ( exp ) : GOTOF    */
  void np32_else();                                            /* else : GOTO           */
  void np33_fin_if();                                          /* rellena el salto      */
  void np34_inicio_while();                                    /* guarda el regreso     */
  void np35_gotof_while(Pos p);                                /* while ( exp ) : GOTOF */
  void np36_fin_while();                                       /* GOTO regreso, rellena */

  /* ---------- Llamadas a funciones (NP37–NP41) ---------- */
  void np37_id_factor(const std::string& id, Pos p);           /* id en FACTOR          */
  void np38_inicio_llamada();                                  /* ( : genera ERA        */
  void np39_parametro(Pos p);                                  /* argumento : PARAM     */
  void np40_fin_llamada();                                     /* ) : genera GOSUB      */
  void np41_resultado_llamada(Pos p);                          /* valor de retorno      */

  /* ---------- Return (NP42) ---------- */
  void np42_return(Pos p);                                     /* return EXP : RETURN   */

  const std::vector<Cuadruplo>& fila() const { return fila_; }
  bool pilas_vacias() const;
  void imprimir(std::ostream& os) const;           /* la fila de cuádruplos           */
  void imprimir_memoria(std::ostream& os) const;   /* direcciones, constantes, recursos */

private:
  struct Operando {
    int dir;
    std::string nombre;
  };
  struct Llamada {
    const Funcion* f;
    int k;           /* argumentos que lleva */
    Pos pos;
  };

  void meter(int dir, const std::string& nombre, Tipo tipo);   /* push a PilaO y PTipos */
  Operando sacar(Tipo& tipo);                                 /* pop de PilaO y PTipos */
  Operando nuevo_temporal(Tipo tipo, Pos p);
  int constante(const std::string& valor, TipoDir t, Pos p);
  int siguiente() const { return static_cast<int>(fila_.size()) + 1; }   /* número del próximo cuádruplo */
  void agregar(OpCuadruplo op, int izq, const std::string& nizq, int der, const std::string& nder,
               int res, const std::string& nres);
  void rellenar(int cuad, int destino);
  bool arriba_es(std::initializer_list<OpCuadruplo> ops) const;   /* ¿el tope de POper es uno de ops? */
  void generar(Pos p);                                           /* rutina "generar cuádruplo" */
  void gotof(const std::string& estatuto, Pos p);                /* NP31 y NP35 */

  Contexto& sem_;

  std::stack<Operando> pilaO_;      /* PilaO  */
  std::stack<Tipo> pTipos_;         /* PTipos */
  std::stack<OpCuadruplo> pOper_;   /* POper  */
  std::stack<int> pSaltos_;         /* PSaltos */
  std::stack<Llamada> pLlamadas_;   /* PLlamadas */
  std::vector<Cuadruplo> fila_;     /* Fila de cuádruplos */
  int temporales_ = 0;              /* para los nombres t1, t2, ... */

  std::string id_estatuto_;         /* NP20: id guardado de la asignación */
  Pos pos_estatuto_;
  std::string id_llamada_;          /* NP20/NP37: id que puede ser una llamada */
  Pos pos_llamada_;
  const Funcion* ultima_llamada_ = nullptr;   /* NP40 -> NP41 */
};

} // namespace semantica
