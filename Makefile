CXX = g++
CXXFLAGS = -Wall -std=c++11

escalonador: src/main.cpp src/escalonador.cpp src/escalonador.h
	$(CXX) $(CXXFLAGS) -o escalonador src/main.cpp src/escalonador.cpp

testes: escalonador
	bash testes/executar_testes.sh

clean:
	rm -f escalonador
