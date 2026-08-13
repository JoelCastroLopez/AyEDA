// Universidad de La Laguna
// Escuela Superior de Ingenieria y Tecnologia
// Grado en Ingenieria Informatica
// Asignatura: Algoritmia y estructuras de datos avanzados
// Practica 5: Algoritmos de ordenacion
// Autor: Joel Castro López
// Correo: alu0101485515@ull.edu.es

#ifndef BURBUJA_H
#define BURBUJA_H

#include "sequence.h"

template<class Key>
void burbuja(staticSequence<Key>& sequence, int size, std::string traza) {
  for (int i = 1; i < size; i++) {
    for (int j = size - 1; j >= i; j--) {
      if (sequence[j] < sequence[j - 1]) {
        sequence.swap(j, j - 1);
      }
    }
    if (traza) {
      std::cout << "Iteración " << i << ": ";
      sequence.print();
    }
  }
}

#endif