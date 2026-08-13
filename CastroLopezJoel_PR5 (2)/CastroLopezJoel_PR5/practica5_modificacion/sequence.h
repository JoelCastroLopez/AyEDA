// Universidad de La Laguna
// Escuela Superior de Ingenieria y Tecnologia
// Grado en Ingenieria Informatica
// Asignatura: Algoritmia y estructuras de datos avanzados
// Practica 5: Algoritmos de ordenacion
// Autor: Joel Castro López
// Correo: alu0101485515@ull.edu.es

#ifndef SEQUENCE_H 
#define SEQUENCE_H

#include <iostream>
#include <vector>
#include <algorithm>
#include <list>
#include <stdexcept>

template <class Key>
class Sequence {
  public: 
    virtual bool isFull() const { return false; }
    virtual bool search(const Key& k) const = 0;
    virtual bool insert(const Key& k) = 0;
    virtual ~Sequence() {}

    virtual Key& operator[](const int position) = 0 ;

};

template <class Key>
class staticSequence: public Sequence<Key> {
  public: 
    // Constructor
    staticSequence(unsigned blockSize) : size_(blockSize), count(0) {
      data.resize(blockSize);
    }

    // Verificar si el bloque está lleno
    bool isFull() const override {
      return count >= size_; 
    }

    // Buscar clave en el bloque 
    bool search(const Key& k) const override {
      return std::find(data.begin(), data.begin() + count, k) != data.begin() + count;
    }
    
    // Insertar una clave
    bool insert(const Key& k) override {
      if (isFull()) return false;
      if (search(k)) return false; 
      data[count] = k; 
      ++count;
      return true; 
    }
    
    // Inicio de la practica 5
    // Sobrecarga del operador [] para acceder a los elementos de la seceuencia
    virtual Key& operator[](const int position) override {
      if (position < 0 || position >= size_) {
        throw std::out_of_range("Indice fuera del rango");
      }
      return data[position];
    }

    void swap(const int& i, const int& j) {
      Key aux = data[i]; // Guarda el valor de data[i] en aux
      data[i] = data[j]; // Sobrescribe data[i] con data[j]
      data[j] = aux;     // Asigna el valor original de data[i] (almacenado en aux) a data[j]
    }
    
    void print() {
      for (int i = 0; i < size_; ++i) {
        std::cout << data[i] << " ";
      }
      std::cout << std::endl;
    }

  private: 
    std::vector<Key> data;
    unsigned size_; 
    unsigned count; 
};

#endif // SEQUENCE_H