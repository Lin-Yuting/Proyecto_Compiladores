# Compila el analizador de Baby_Duck.
# Requiere: flex, bison (3.8 o más nuevo) y g++.
#
#   make              construye ./babyduck
#   make test         corre el test plan (tests/test_XX.bd + tests/esperados.txt)
#   make clean        borra lo generado

CXX      = g++
CXXFLAGS = -std=c++17 -Wall

babyduck: parser.cpp lexer.cpp main.cpp semantica.cpp cuadruplos.cpp memoria.cpp
	$(CXX) $(CXXFLAGS) -o $@ parser.cpp lexer.cpp main.cpp semantica.cpp cuadruplos.cpp memoria.cpp

parser.cpp parser.hpp location.hh: parser.y
	bison -o parser.cpp parser.y

lexer.cpp: lexer.l parser.hpp
	flex -o lexer.cpp lexer.l

test: babyduck
	@bash run_tests.sh

clean:
	rm -f babyduck parser.cpp parser.hpp location.hh lexer.cpp

.PHONY: test clean
