// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 4
// COMENTARIOS: Inicialización de la clase feRedispersion

#ifndef FE_REDISPERSION_H
#define FE_REDISPERSION_H

#include <cstdlib>
#include "explorationFunction.h"

template<class Key>
class feRedispersion : public ExplorationFunction<Key> {
  public:
    // g(k, i) = f^(i)(k) [cite: 34]
    unsigned operator()(const Key& k, unsigned i) const override {
      srand(static_cast<long>(k)); // Inicializa semilla con la clave
      unsigned result = 0;
      // Realiza 'i' llamadas a rand() y devuelve la última
      for (unsigned j = 0; j < i; ++j) {
        result = rand();
      }
      return result;
    }
};

#endif