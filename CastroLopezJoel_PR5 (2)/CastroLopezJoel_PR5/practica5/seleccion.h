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
void seleccion(staticSequence<Key>& sequence, int size, bool traza) {
  for (int i = 0; i < size - 1; i++) {
    int min = i;
    for (int j = i + 1; j < size; j++) {
      if (sequence[j] < sequence[min]) {
        min = j;
      }
    }
    sequence.swap(i, min);
    
    if (traza) {
      std::cout << "Iteración " << i + 1 << ": ";
      sequence.print();
    }
  }
}

#endif