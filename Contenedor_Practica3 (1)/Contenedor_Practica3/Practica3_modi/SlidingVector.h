// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 3 
// COMENTARIOS: Inicialización de la clase SlidingVector

#ifndef SLIDINGVECTOR_H
#define SLIDINGVECTOR_H

#include <vector>
#include "SVException.h"

template <typename T>
class SlidingVector {
  public:
    // Constructor:
    SlidingVector(int min = 0, int max = -1) : index_min_(min), index_max_(max) {
      if (max >= min) {
        v_.resize(max - min + 1);
      }
    }

    // Operador que va a devolver la excepción correspondiente
    T& operator[](int i) {
      // Si el índice pedido está fuera del rango, lanzamos la excepción
      if (i < index_min_ || i > index_max_) {
        throw SVException(i); 
      }
      // Ontención del valor real en el vector
      return v_[i - index_min_];
    }

    // Versión constante del operador
    const T& operator[](int i) const {
      if (i < index_min_ || i > index_max_) {
        throw SVException(i);
      }
      return v_[i - index_min_];
    }

    // Añadir por el final
    void push_back(const T& dato) {
      v_.push_back(dato);
      index_max_++;
    }

    // Añadir por el principio
    void push_front(const T& dato) {
      v_.insert(v_.begin(), dato);
      index_min_--;
    }

    // Getters para que el Tape sepa dónde están los límites actuales
    int get_min() const { return index_min_; }
    int get_max() const { return index_max_; }
    int size() const { return v_.size(); }

  private:
    std::vector<T> v_;
    int index_min_;
    int index_max_;
};

#endif