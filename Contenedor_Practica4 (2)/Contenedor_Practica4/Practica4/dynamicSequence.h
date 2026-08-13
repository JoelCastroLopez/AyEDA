// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 4
// COMENTARIOS: Inicialización de la clase dynamicSequence

#ifndef DYNAMIC_SEQUENCE_H
#define DYNAMIC_SEQUENCE_H

#include <vector>
#include <algorithm>
#include "sequence.h"

template<class Key>
class dynamicSequence : public Sequence<Key> { // Hereda de Sequence 
  public:
    // Método de búsqueda
    bool search(const Key& k) const override {
      // Buscamos k en nuestro contenedor dinámico
      for (const auto& elemento : datos_) {
        if (elemento == k) return true; // Si lo encuentra, retorna true 
      }
      return false; // En otro caso, false 
    }

    // Método de inserción
    bool insert(const Key& k) override {
      // Primero comprobamos si ya existe para evitar duplicados
      if (search(k)) return false; 
      
      datos_.push_back(k); // Insertamos en la estructura dinámica
      return true; // Si lo puede insertar, retorna true 
    }

    // Método para imprimir el contenido
    void print() const override {
      if (datos_.empty()) {
        std::cout << "[-]";
      } else {
        std::cout << "[";
        for (size_t i = 0; i < datos_.size(); ++i) {
          std::cout << datos_[i];
          if (i < datos_.size() - 1) std::cout << ", ";
        }
        std::cout << "]";
      }
    }

  private:
    std::vector<Key> datos_; // Estructura dinámica para sinónimos 
};

#endif