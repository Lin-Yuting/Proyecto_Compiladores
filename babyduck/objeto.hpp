/* ============================================================
 * objeto.hpp — Archivo OBJ de Baby_Duck (lado del compilador)
 *
 * Al terminar la compilación se escribe este archivo. Es lo único que
 * recibe la máquina virtual (que lo lee con su propio cargador.cpp):
 *   - el Directorio de Funciones reducido a lo que se necesita al ejecutar
 *     (inicio, recursos para el ERA, direcciones de parámetros y de retorno)
 *   - la tabla de constantes (dirección, tipo, valor)
 *   - la fila de cuádruplos con direcciones virtuales
 *
 * En el OBJ, ERA y GOSUB nombran a la función por su índice en
 * "funciones" (0 es el programa).
 * ============================================================ */

#pragma once

#include <iosfwd>
#include <string>
#include <vector>

#include "cuadruplos.hpp"

namespace semantica {

struct FuncionObj {
  std::string nombre;
  int inicio = 0;                 /* primer cuádruplo de su cuerpo (0 en el programa) */
  Recursos variables;             /* globales (programa) o locales (función) */
  Recursos temporales;
  int dir_retorno = -1;           /* int/float: dirección global de su valor */
  std::vector<int> parametros;    /* dirección local de cada parámetro, en orden */
};

struct Objeto {
  std::vector<FuncionObj> funciones;   /* funciones[0] es el programa */
  std::vector<Constante> constantes;
  std::vector<Cuadruplo> cuadruplos;
};

/* Arma el OBJ a partir de lo que dejó la compilación. */
Objeto construir_objeto(const Contexto& sem, const GeneradorCuadruplos& gen);

void escribir_objeto(std::ostream& os, const Objeto& obj);

} // namespace semantica
