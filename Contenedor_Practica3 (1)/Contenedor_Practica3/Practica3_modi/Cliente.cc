// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Función main del programa

#include <iostream>
#include <vector>
#include <fstream>

#include "Tools.h"
#include "Tape.h"
#include "Ant.h"
#include "Simulator.h"


int main(int argc, char* argv[]) {
  Usage(argc, argv[1]);
  try {
    Simulator simulador(argv[1]);
  } catch(const ExceptionColor& exception) {
    std::cerr << 
  }
  simulador.Comenzar();
  std::cout << "FIN DE SIMULACIÓN" << std::endl;

  return 0;
}