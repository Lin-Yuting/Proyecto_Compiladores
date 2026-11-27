/* ============================================================
 * vm_main.cpp — Programa principal de la máquina virtual
 *
 *   ./babyduck_vm programa.obj            carga el OBJ y lo ejecuta
 *   ./babyduck_vm --traza programa.obj    además muestra en la salida de
 *                                         errores cada ERA, PARAM, GOSUB y
 *                                         ENDFUNC con la memoria que crea,
 *                                         duerme y despierta
 *
 * El OBJ lo deja el compilador:  ./babyduck programa.bd  ->  programa.obj
 * La máquina virtual solo tiene ese archivo: no usa nada del compilador.
 *
 * Código de salida: 0 si llega a END, 1 si el OBJ no se puede leer,
 * 2 si hay un error de ejecución.
 * ============================================================ */

#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>

#include "maquina_virtual.hpp"

int main(int argc, char** argv)
{
  bool traza = false;
  const char* archivo = nullptr;
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "--traza") == 0) traza = true;
    else archivo = argv[i];
  }
  if (!archivo) {
    std::cerr << "uso: " << argv[0] << " [--traza] programa.obj\n";
    return 1;
  }

  std::ifstream entrada(archivo);
  if (!entrada) {
    std::perror(archivo);
    return 1;
  }

  vm::Programa prog;
  try {
    prog = vm::cargar_obj(entrada);
  } catch (const std::exception& e) {
    std::cerr << archivo << ": " << e.what() << '\n';
    return 1;
  }

  try {
    vm::MaquinaVirtual maquina(prog, std::cin, std::cout, traza ? &std::cerr : nullptr);
    maquina.ejecutar();
  } catch (const vm::ErrorEjecucion& e) {
    std::cout.flush();
    std::cerr << "Error de ejecución en el cuádruplo " << e.cuadruplo << ": " << e.what() << '\n';
    return 2;
  }
  return 0;
}
