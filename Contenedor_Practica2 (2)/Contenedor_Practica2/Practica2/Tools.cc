// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Implementación de funciones auxiliares del programa

#include "Tools.h"

// Comprobación de argc y argv
void Usage(int argc, std::string argv1) {
  if (argc != 2) {
    std::cerr << "El numero de elementos pasados no es el correcto, por favor, introdúcelo de la siguiente manera: "
                 "./practica1 archivo.txt" << std::endl;
    exit(EXIT_FAILURE);
  }
  if (argv1 == "--help") {
    std::cout << "La forma para ejecutar el programa es la siguiente: ./practica1 archivo.txt" << std::endl;
    std::cout << "Este programa hace una simulación de la hormiga de Langton" << std::endl;
    exit(EXIT_SUCCESS);
  }
}

// Función para verificar direcciones
Direction Parse_direction(char dir) {
  switch (dir) {
    case '^':
      return Direction::Up;
    case 'v':
      return Direction::Down;
    case '<':
      return Direction::Left;
    case '>':
      return Direction::Right;
    default:
      std::cerr << "Error: El carácter de dirección '" << dir << "' no es válido. Use (^, v, <, >)." << std::endl;
      exit(EXIT_FAILURE);
  }
}