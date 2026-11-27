# Compila el analizador de Baby_Duck.
# Requiere: flex, bison (3.8 o más nuevo) y g++.
#
#   make              construye ./babyduck
#   make test         corre el test plan (tests/test_XX.bd + tests/esperados.txt)
#   make clean        borra lo generado
#   make babyduck_vm  construye la máquina virtual (lee un .obj)
#   make test-vm      corre los casos de ejecución (tests_vm/)

CXX      = g++
CXXFLAGS = -std=c++17 -Wall

babyduck: parser.cpp lexer.cpp main.cpp semantica.cpp cuadruplos.cpp memoria.cpp objeto.cpp
	$(CXX) $(CXXFLAGS) -o $@ parser.cpp lexer.cpp main.cpp semantica.cpp cuadruplos.cpp memoria.cpp objeto.cpp

# La máquina virtual es un programa aparte: no usa ningún archivo del compilador.
babyduck_vm: vm_main.cpp cargador.cpp maquina_virtual.cpp maquina_virtual.hpp
	$(CXX) $(CXXFLAGS) -o $@ vm_main.cpp cargador.cpp maquina_virtual.cpp

parser.cpp parser.hpp location.hh: parser.y
	bison -o parser.cpp parser.y

lexer.cpp: lexer.l parser.hpp
	flex -o lexer.cpp lexer.l

test: babyduck
	@bash run_tests.sh

test-vm: babyduck babyduck_vm
	@bash run_tests_vm.sh

clean:
	rm -f babyduck parser.cpp parser.hpp location.hh lexer.cpp
	rm -f babyduck_vm *.obj tests/*.obj tests_vm/*.obj ejemplos/*.obj

.PHONY: test test-vm clean
