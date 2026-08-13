// Universidad de La Laguna
// Escuela Superior de Ingenieria y Tecnologia
// Grado en Ingenieria Informatica
// Asignatura: Algoritmia y estructuras de datos avanzados
// Practica 5: Algoritmos de ordenacion
// Autor: Joel Castro López
// Correo: alu0101485515@ull.edu.es

#ifndef SELECCION_H
#define SELECCION_H

#include "sequence.h"

template<class Key>
void seleccion(staticSequence<Key>& sequence, int size, std::string log_level) {
  // Nivel INFO
  if (log_level == "INFO") {
    std::cout << "[INFO] Iniciando Seleccion con " << size << " elementos." << std::endl;
  }

  // NIVEL WARN: Si el tamaño es muy pequeño para ser ordenado
  if (log_level == "WARN" && size < 2) {
    std::cout << "[WARN] Intentando ordenar una secuencia de menos de 2 elementos." << std::endl;
  }


  for (int i = 0; i < size - 1; i++) {
    int min = i;
    for (int j = i + 1; j < size; j++) {
      if (sequence[j] < sequence[min]) {
        min = j;
      }
    }
    sequence.swap(i, min);
    
    // Nivel DEBUG o TRACE (Nivel 2)
    if (log_level == "TRACE") {
      std::cout << "[TRACE] Iteración " << i + 1 << ": ";
      sequence.print();
    } else if (log_level == "DEBUG") {
      std::cout << "[DEBUG] Iteración " << i + 1 << ": ";
      sequence.print();
    }
  }

  if (log_level == "INFO") {
    std::cout << "[INFO] Fin de la ordenacion." << std::endl;
  }
}

#endif