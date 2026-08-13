// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 4
// COMENTARIOS: Función main

#include <ctime>

#include "tools.h"

int main(int argc, char* argv[]) {
  std::srand(std::time(nullptr));
  Usage(argc);
  ProcesoTabla(argc, argv);

  return 0;
}