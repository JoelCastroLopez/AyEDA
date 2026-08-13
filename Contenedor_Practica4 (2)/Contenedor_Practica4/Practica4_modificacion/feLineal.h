// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 4
// COMENTARIOS: Inicialización de la clase feLineal

#ifndef FE_LINEAL_H
#define FE_LINEAL_H

#include "explorationFunction.h"

template<class Key>
class feLineal : public ExplorationFunction<Key> {
  public:
    // g(k, i) = i 
    unsigned operator()(const Key& k, unsigned i) const override {
      return i; 
    }
};

#endif