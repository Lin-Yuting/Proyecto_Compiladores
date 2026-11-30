/* ============================================================
 * objeto.cpp — Construir y escribir el archivo OBJ (compilador).
 *              La máquina virtual lo lee con cargador.cpp.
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

#include "objeto.hpp"

#include <map>
#include <ostream>

namespace semantica {

/* ---------------- Construir ---------------- */

Objeto construir_objeto(const Contexto& sem, const GeneradorCuadruplos& gen)
{
  Objeto obj;
  std::map<std::string, int> indice;

  for (const Funcion* f : sem.dir_func.en_orden()) {
    FuncionObj fo;
    fo.nombre = f->nombre;
    fo.inicio = f->cuad_inicio;
    fo.variables = f->variables_usadas;
    fo.temporales = f->temporales_usados;
    fo.dir_retorno = f->dir_retorno;
    for (const Variable* v : f->variables.en_orden())
      if (v->parametro) fo.parametros.push_back(v->dir);
    indice[f->nombre] = static_cast<int>(obj.funciones.size());
    obj.funciones.push_back(fo);
  }

  obj.constantes = sem.mem.constantes();

  /* ERA y GOSUB llevan el nombre de la función; en el OBJ, su índice.
     RETURN ya trae direcciones (valor y dir_retorno): no cambia. */
  obj.cuadruplos = gen.fila();
  for (Cuadruplo& q : obj.cuadruplos) {
    if (q.op == OpCuadruplo::Era) q.res = indice.at(q.nres);
    if (q.op == OpCuadruplo::Gosub) q.izq = indice.at(q.nizq);
  }
  return obj;
}

/* ---------------- Escribir ---------------- */

void escribir_objeto(std::ostream& os, const Objeto& obj)
{
  os << "BABYDUCK-OBJ 1\n";

  os << "# nombre inicio var_int var_float temp_int temp_float temp_bool dir_retorno n_params parametros...\n"
     << "FUNCIONES " << obj.funciones.size() << '\n';
  for (const FuncionObj& f : obj.funciones) {
    os << f.nombre << ' ' << f.inicio << ' ' << f.variables.ints << ' ' << f.variables.floats << ' '
       << f.temporales.ints << ' ' << f.temporales.floats << ' ' << f.temporales.bools << ' '
       << f.dir_retorno << ' ' << f.parametros.size();
    for (int p : f.parametros) os << ' ' << p;
    os << '\n';
  }

  os << "# direccion tipo valor\n"
     << "CONSTANTES " << obj.constantes.size() << '\n';
  for (const Constante& c : obj.constantes)
    os << c.dir << ' ' << MemoriaVirtual::nombre(c.tipo) << ' ' << c.valor << '\n';

  os << "# codigo izq der res\n"
     << "# codigos: 0 +  1 -  2 *  3 /  4 >  5 <  6 !=  7 =  8 NEG  9 PRINT  10 READ\n"
     << "#          12 GOTO  13 GOTOF  14 ERA  15 PARAM  16 GOSUB  17 ENDFUNC  18 END  19 RETURN\n"
     << "CUADRUPLOS " << obj.cuadruplos.size() << '\n';
  for (std::size_t i = 0; i < obj.cuadruplos.size(); ++i) {
    const Cuadruplo& q = obj.cuadruplos[i];
    os << static_cast<int>(q.op) << ' ' << q.izq << ' ' << q.der << ' ' << q.res
       << "   # " << (i + 1) << ' ' << simbolo(q.op) << '\n';
  }
  os << "FIN\n";
}

} // namespace semantica
