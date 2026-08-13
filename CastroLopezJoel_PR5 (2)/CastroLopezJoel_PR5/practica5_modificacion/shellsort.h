// Universidad de La Laguna
// Escuela Superior de Ingenieria y Tecnologia
// Grado en Ingenieria Informatica
// Asignatura: Algoritmia y estructuras de datos avanzados
// Practica 5: Algoritmos de ordenacion
// Autor: Joel Castro López
// Correo: alu0101485515@ull.edu.es

#ifndef SHELLSORT_H
#define SHELLSORT_H

#include <iostream>
#include <vector>
#include "sequence.h"

template<class Key>
int deltasort(int delta, staticSequence<Key>& sequence, int sequenceSize) {
  int contador_comparaciones{0};
  Key x;  
  int j;
  for (int i = delta; i < sequenceSize; i++) {
    x = sequence[i]; 
    j = i; 
    while ((j >= delta) && (x < sequence[j - delta])) {
      sequence[j] = sequence[j - delta];
      j = j - delta; 
      contador_comparaciones++;
    }
    sequence[j] = x;
  }
  return contador_comparaciones;
}

template<class Key>
void shellsort(staticSequence<Key>& sequence, int sequenceSize, std::string traza, double alpha) {
  int contador_iteraciones{0};
  int total_comparaciones{0}; // Para acumular el total de todas las pasadas
  size_t delta = sequenceSize;

  while (delta > 1) {
    delta = static_cast<size_t>(delta * alpha);
    // Si al multiplicar por alpha el delta es 0, lo forzamos a 1 para terminar
    if (delta < 1) delta = 1; 

    int comps_pasada = deltasort(delta, sequence, sequenceSize);
    total_comparaciones += comps_pasada;
    contador_iteraciones++;

    if (traza) {
      std::cout << "Iteración " << contador_iteraciones << " (Delta " << delta << "): ";
      sequence.print();
    }
  }
}

#endif //SHELLSORT_H