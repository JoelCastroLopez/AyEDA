// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 4
// COMENTARIOS: Inicialización de la clase fdModule

#ifndef FD_MODULE_H
#define FD_MODULE_H

#include "dispersionFunction.h"

template<class Key>
class fdModule : public DispersionFunction<Key> {
  public:
    // El constructor recibe el tamaño de la tabla
    fdModule(unsigned tableSize) : tableSize_(tableSize) {}

    // h(k) = k % tableSize
    unsigned operator()(const Key& k) const override {
      return static_cast<long>(k) % tableSize_;
    }

  private:
    unsigned tableSize_;
};

#endif