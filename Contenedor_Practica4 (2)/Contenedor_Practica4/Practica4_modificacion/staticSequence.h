// AUTOR: Joel Castro López
// FECHA: 02/02/2026
// EMAIL: alu0101485515@ull.edu.es
// VERSION: 1.0
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 4
// COMENTARIOS: Inicialización de la clase staticSequence

#ifndef STATIC_SEQUENCE_H
#define STATIC_SEQUENCE_H

#include <vector>
#include "sequence.h"

template <class Key>
class staticSequence : public Sequence<Key> {
  public:
    // El constructor recibe el tamaño máximo del bloque
    staticSequence(unsigned blockSize = 0) : blockSize_(blockSize) {}

    // Método de búsqueda
    bool search(const Key &k) const override {
      for (const auto &elemento : datos_) {
        if (elemento == k) {
          return true;
        }
      }
      return false;
    }

    // Método de inserción
    bool insert(const Key &k) override {
      // Si ya existe o si el bloque está lleno, no podemos insertar
      if (search(k) || isFull()) {
        return false;
      }
      datos_.push_back(k);
      return true;
    }

    // Método específico: Comprueba si el bloque llegó a su límite
    bool isFull() const {
      return datos_.size() >= blockSize_;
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
    std::vector<Key> datos_; // Usamos vector pero limitado por blockSize_
    unsigned blockSize_;     // Capacidad máxima del bloque
};

#endif