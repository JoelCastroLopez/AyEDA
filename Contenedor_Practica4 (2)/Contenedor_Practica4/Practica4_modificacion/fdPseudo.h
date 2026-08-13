// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 4
// COMENTARIOS: Inicialización de la clase fdPseudo

#ifndef FD_PSEUDO_H
#define FD_PSEUDO_H

#include <cstdlib>
#include "dispersionFunction.h"

template<class Key>
class fdPseudo : public DispersionFunction<Key> {
  public:
    fdPseudo(unsigned tableSize) : tableSize_(tableSize) {}

    unsigned operator()(const Key& k) const override {
      srand(static_cast<long>(k));
      return rand() % tableSize_;
    }

  private:
    unsigned tableSize_;
};

#endif