// Universidad de La Laguna
// Escuela Superior de Ingenieria y Tecnologia
// Grado en Ingenieria Informatica
// Asignatura: Algoritmia y estructuras de datos avanzados
// Practica 4: Busqueda por dispersion
// Autor: Joel Castro López
// Correo: alu0101485515@ull.edu.es

#ifndef SORTMETHOD_H  
#define SORTMETHOD_H

#include <iostream>
#include "sequence.h"

#include "seleccion.h"
#include "burbuja.h"
#include "mergesort.h"
#include "heapsort.h"
#include "shellsort.h"

template<class Key>
class SortMethod {
  public: 
    SortMethod(staticSequence<Key>& sequence, int size) : sequence_(sequence), size_(size) {}
    virtual void Sort() = 0;
    virtual ~SortMethod() {}
    
  protected: 
    staticSequence<Key>& sequence_;
    int size_; 
};

template<class Key>
class SeleccionSort : public SortMethod<Key> {
  public: 
    SeleccionSort(staticSequence<Key>& sequence, int size, std::string log) : SortMethod<Key>(sequence, size), tipo_log_(log) {}
    void Sort() override {
      seleccion<Key>(this->sequence_, this->size_, this->tipo_log_);
    }
  private: 
    std::string tipo_log_;
};

template<class Key>
class BurbujaSort : public SortMethod<Key> {
  public: 
    BurbujaSort(staticSequence<Key>& sequence, int size, std::string log) : SortMethod<Key>(sequence, size), traza_(traza) {}
    void Sort() override {
      burbuja<Key>(this->sequence_, this->size_, this->traza_);
    }
  private:
    std::string tipo_log_;
};

template<class Key>
class MergeSortMethod : public SortMethod<Key> {
  public:
    MergeSortMethod(staticSequence<Key>& sequence, int size, std::string log) : SortMethod<Key>(sequence, size), traza_(traza) {}
    void Sort() override {
      mergesort<Key>(this->sequence_, 0, this->size_ - 1, this->traza_);
    }
  private:
    std::string tipo_log_;
};

template<class Key>
class HeapSortMethod : public SortMethod<Key> {
  public:
    HeapSortMethod(staticSequence<Key>& sequence, int size, std::string log) : SortMethod<Key>(sequence, size), traza_(traza) {}
    void Sort() override {
      heapsort<Key>(this->sequence_, this->size_, this->traza_);
    }
  private:
    std::string tipo_log_;
};

template<class Key>
class ShellSortMethod : public SortMethod<Key> {
  public:
    ShellSortMethod(staticSequence<Key>& sequence, int size, std::string log, double alpha) 
      : SortMethod<Key>(sequence, size), traza_(traza), alpha_(alpha) {}
    void Sort() override {
      shellsort<Key>(this->sequence_, this->size_, this->traza_, this->alpha_);
    }
  private:
    std::string tipo_log_;
    double alpha_;
};

#endif