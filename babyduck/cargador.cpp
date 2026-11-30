/* ============================================================
 * cargador.cpp — La máquina virtual lee el archivo OBJ
 *
 * Formato (texto; las líneas que empiezan con # son comentarios):
 *
 *   BABYDUCK-OBJ 1
 *   FUNCIONES n
 *   nombre inicio var_int var_float temp_int temp_float temp_bool dir_retorno n_params p1 p2 ...
 *   CONSTANTES n
 *   dirección tipo valor
 *   CUADRUPLOS n
 *   código izq der res
 *   FIN
 * ============================================================ */

#include "maquina_virtual.hpp"

#include <istream>
#include <sstream>

namespace vm {

namespace {

/* Siguiente línea que no esté vacía ni sea comentario. */
bool siguiente_linea(std::istream& is, std::string& linea)
{
  while (std::getline(is, linea)) {
    std::size_t i = linea.find_first_not_of(" \t\r");
    if (i == std::string::npos || linea[i] == '#') continue;
    if (linea.back() == '\r') linea.pop_back();
    return true;
  }
  return false;
}

/* Lee "PALABRA n" y regresa n. */
std::size_t encabezado(std::istream& is, const std::string& esperado)
{
  std::string linea, palabra;
  std::size_t n = 0;
  if (!siguiente_linea(is, linea)) throw std::runtime_error("OBJ incompleto: falta " + esperado);
  std::istringstream ss(linea);
  if (!(ss >> palabra >> n) || palabra != esperado)
    throw std::runtime_error("OBJ inválido: se esperaba " + esperado + " y se leyó '" + linea + "'");
  return n;
}

} // namespace

Programa cargar_obj(std::istream& is)
{
  Programa prog;
  std::string linea, palabra;
  int version = 0;

  if (!siguiente_linea(is, linea)) throw std::runtime_error("OBJ vacío");
  std::istringstream cab(linea);
  if (!(cab >> palabra >> version) || palabra != "BABYDUCK-OBJ" || version != 1)
    throw std::runtime_error("no es un OBJ de BabyDuck");

  /* Directorio de funciones (lo que pide la ejecución) */
  std::size_t n = encabezado(is, "FUNCIONES");
  for (std::size_t i = 0; i < n; ++i) {
    if (!siguiente_linea(is, linea)) throw std::runtime_error("OBJ incompleto en FUNCIONES");
    std::istringstream ss(linea);
    Funcion f;
    std::size_t np = 0;
    if (!(ss >> f.nombre >> f.inicio >> f.variables.ints >> f.variables.floats >> f.temporales.ints
             >> f.temporales.floats >> f.temporales.bools >> f.dir_retorno >> np))
      throw std::runtime_error("OBJ inválido en FUNCIONES: '" + linea + "'");
    for (std::size_t k = 0; k < np; ++k) {
      int p;
      if (!(ss >> p)) throw std::runtime_error("OBJ inválido: faltan parámetros de " + f.nombre);
      f.parametros.push_back(p);
    }
    prog.funciones.push_back(f);
  }
  if (prog.funciones.empty()) throw std::runtime_error("OBJ inválido: no tiene programa");

  /* Tabla de constantes */
  n = encabezado(is, "CONSTANTES");
  for (std::size_t i = 0; i < n; ++i) {
    if (!siguiente_linea(is, linea)) throw std::runtime_error("OBJ incompleto en CONSTANTES");
    std::istringstream ss(linea);
    Constante c;
    if (!(ss >> c.dir >> c.tipo) || (c.tipo != "int" && c.tipo != "float" && c.tipo != "string"))
      throw std::runtime_error("OBJ inválido en CONSTANTES: '" + linea + "'");
    std::getline(ss, c.valor);
    if (!c.valor.empty() && c.valor[0] == ' ') c.valor.erase(0, 1);   /* un letrero puede tener espacios */
    prog.constantes.push_back(c);
  }

  /* Cuádruplos (los códigos válidos van de 0 a 19, RETURN) */
  n = encabezado(is, "CUADRUPLOS");
  for (std::size_t i = 0; i < n; ++i) {
    if (!siguiente_linea(is, linea)) throw std::runtime_error("OBJ incompleto en CUADRUPLOS");
    std::istringstream ss(linea);
    Cuadruplo q;
    if (!(ss >> q.op >> q.izq >> q.der >> q.res) || q.op < SUMA || q.op > RETURN)
      throw std::runtime_error("OBJ inválido en el cuádruplo " + std::to_string(i + 1));
    prog.cuadruplos.push_back(q);
  }

  if (!siguiente_linea(is, linea) || linea.rfind("FIN", 0) != 0)
    throw std::runtime_error("OBJ incompleto: falta FIN");
  return prog;
}

} // namespace vm
