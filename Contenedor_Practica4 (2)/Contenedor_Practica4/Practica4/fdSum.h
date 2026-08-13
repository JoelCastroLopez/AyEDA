// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 4
// COMENTARIOS: Inicialización de la clase fdSum

#ifndef FD_SUM_H
#define FD_SUM_H

#include "dispersionFunction.h"

template<class Key>
class fdSum : public DispersionFunction<Key> {
  public:
    fdSum(unsigned tableSize) : tableSize_(tableSize) {}

    unsigned operator()(const Key& k) const override {
      long n = static_cast<long>(k);
      unsigned suma = 0;
      while (n > 0) {
        suma += (n % 10);
        n /= 10;
      }
      return suma % tableSize_;
    }

  private:
    unsigned tableSize_;
};

#endif