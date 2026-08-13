// Universidad de La Laguna
// Escuela Superior de Ingenieria y Tecnologia
// Grado en Ingenieria Informatica
// Asignatura: Algoritmia y estructuras de datos avanzados
// Practica 5: Algoritmos de ordenacion
// Autor: Joel Castro López
// Correo: alu0101485515@ull.edu.es

#ifndef MERGESORT_H
#define MERGESORT_H

#include "sequence.h"

template<class Key>
void merge(staticSequence<Key>& seq, int ini, int cen, int fin) {
  int i = ini, j = cen + 1, k = 0;
  int n = fin - ini + 1;
  std::vector<Key> aux(n);

  while (i <= cen && j <= fin) {
    if (seq[i] < seq[j]) aux[k++] = seq[i++];
    else aux[k++] = seq[j++];
  }
  while (i <= cen) aux[k++] = seq[i++];
  while (j <= fin) aux[k++] = seq[j++];

  for (int m = 0; m < n; m++) seq[ini + m] = aux[m];
}

template<class Key>
void mergesort(staticSequence<Key>& sequence, int ini, int fin, std::string traza) {
  if (ini < fin) {
    int cen = (ini + fin) / 2;
    mergesort(sequence, ini, cen, traza);
    mergesort(sequence, cen + 1, fin, traza);
    merge(sequence, ini, cen, fin);
    
    if (traza) {
      std::cout << "Mezcla en rango [" << ini << "-" << fin << "]: ";
      sequence.print();
    }
  }
}

#endif