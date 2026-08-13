// Universidad de La Laguna
// Escuela Superior de Ingenieria y Tecnologia
// Grado en Ingenieria Informatica
// Asignatura: Algoritmia y estructuras de datos avanzados
// Practica 5: Algoritmos de ordenacion
// Autor: Joel Castro López
// Correo: alu0101485515@ull.edu.es

#ifndef HEAPSORT_H
#define HEAPSORT_H

#include <iostream>
#include <vector>

#include "sequence.h"

template<class Key>
void baja(int iterador, staticSequence<Key>& sequence, int sequenceSize) {
  int h1, h2, h;

  while (2 * iterador + 1 < sequenceSize) {  // Mientras tenga hijo izquierdo
    h1 = 2 * iterador + 1;
    h2 = h1 + 1;

    if (h2 >= sequenceSize) {  // Solo hijo izquierdo
      h = h1;
    } else if (sequence[h1] > sequence[h2]) {
      h = h1;
    } else {
      h = h2;
    }

    if (sequence[h] <= sequence[iterador]) break;

    sequence.swap(iterador, h);
    iterador = h;
  }
}

template<class Key>
void heapsort(staticSequence<Key>& sequence, int sequenceSize, std::string traza) {
  // Crear el heap 
  int iteracion{0};

  for (int i = sequenceSize / 2 - 1; i >= 0; i--) {
    baja(i, sequence, sequenceSize);
    if (traza) {
      std::cout << "Iteración " << iteracion++ << ": ";
      sequence.print();
    }
    
  }

  // Extraer elementos del heap
  for (int i = sequenceSize - 1; i > 0; i--) {
    sequence.swap(0, i);
    baja(0, sequence, i);
    if (traza) {
      std::cout << "Iteración " << iteracion++ << ": ";
      sequence.print();
    } 
  }
}


#endif //HEAPSORT_H