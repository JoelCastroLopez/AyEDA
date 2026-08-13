// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 4
// COMENTARIOS: Inicialización de la clase feDouble

#ifndef FE_DOUBLE_H
#define FE_DOUBLE_H

#include "explorationFunction.h"
#include "dispersionFunction.h"

template<class Key>
class feDouble : public ExplorationFunction<Key> {
  public:
    // El constructor recibe una referencia a otra función de dispersión
    feDouble(const DispersionFunction<Key>& f) : disp_aux_(f) {}

    // g(k, i) = f(k) * i
    unsigned operator()(const Key& k, unsigned i) const override {
      return disp_aux_(k) * i;
    }

  private:
    const DispersionFunction<Key>& disp_aux_; // Función auxiliar f(k)
};

#endif