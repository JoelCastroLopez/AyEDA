// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 4
// COMENTARIOS: Inicialización de la clase hashTable

#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <vector>
#include "sequence.h"
#include "staticSequence.h"
#include "dynamicSequence.h"
#include "dispersionFunction.h"
#include "explorationFunction.h"

// Clase genérica (dispersión cerrada)
template<class Key, class Container = staticSequence<Key>>
class HashTable : public Sequence<Key> {
 public:
  //Constructor con parámetros específicos 
  HashTable(unsigned tableSize, const DispersionFunction<Key>& fd, const ExplorationFunction<Key>& fe, unsigned blockSize) : tableSize_(tableSize), fd_(fd), fe_(fe), blockSize_(blockSize) {
    table_.resize(tableSize_);
    for (unsigned i = 0; i < tableSize_; ++i) {
      table_[i] = new Container(blockSize_);
    }
  }

  ~HashTable() {
    for (auto ptr : table_) delete ptr;
  }

  // Métodos de la interfaz Sequence 
  bool search(const Key& k) const override {
    unsigned pos = fd_(k);
    for (unsigned i = 0; i < tableSize_; ++i) {
      unsigned actualPos = (pos + fe_(k, i)) % tableSize_;
      if (table_[actualPos]->search(k)) return true;
      
      // Si el bloque no está lleno, el elemento no existe
      if (!static_cast<staticSequence<Key>*>(table_[actualPos])->isFull()) break;
    }
    return false;
  }

  bool insert(const Key& k) override {
    unsigned pos = fd_(k);
    for (unsigned i = 0; i < tableSize_; ++i) {
      unsigned actualPos = (pos + fe_(k, i)) % tableSize_;
      if (table_[actualPos]->insert(k)) return true;
    }
    return false; // Tabla llena tras agotar exploración
  }

  // Método para imprimir el estado de la tabla
  void print() const {
    std::cout << "Estado actual de la tabla hash:" << std::endl;
    for (unsigned i = 0; i < tableSize_; ++i) {
      std::cout << "[" << i + 1 << "]: ";
      table_[i]->print();
      std::cout << std::endl;
    }
  }

 private:
  unsigned tableSize_;
  const DispersionFunction<Key>& fd_;
  const ExplorationFunction<Key>& fe_;
  unsigned blockSize_; 
  std::vector<Sequence<Key>*> table_; 
};

// Especialización parcial (dispersión abierta)
template<class Key>
class HashTable<Key, dynamicSequence<Key>> : public Sequence<Key> {
 public:
  // Constructor más simple
  HashTable(unsigned tableSize, const DispersionFunction<Key>& fd) : tableSize_(tableSize), fd_(fd) {
    table_.resize(tableSize_);
    for (unsigned i = 0; i < tableSize_; ++i) {
      table_[i] = new dynamicSequence<Key>();
    }
  }

  ~HashTable() {
    for (auto ptr : table_) delete ptr;
  }

  bool search(const Key& k) const override {
    unsigned pos = fd_(k);
    return table_[pos]->search(k);
  }

  bool insert(const Key& k) override {
    unsigned pos = fd_(k);
    return table_[pos]->insert(k);
  }

  void print() const {
    std::cout << "Estado actual de la tabla hash:" << std::endl;
    for (unsigned i = 0; i < tableSize_; ++i) {
      std::cout << "[" << i + 1 << "]: ";
      table_[i]->print();
      std::cout << std::endl;
    }
  }

 private:
  unsigned tableSize_;
  const DispersionFunction<Key>& fd_;
  std::vector<Sequence<Key>*> table_;
};

#endif