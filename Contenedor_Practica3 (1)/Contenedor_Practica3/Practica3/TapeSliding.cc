// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 3 
// COMENTARIOS: Implementación de la clase TapeSliding

#include "TapeSliding.h"

TapeSliding::TapeSliding(int f, int c, int n) : Tape(f, c, n), malla_dinamica_(0, f - 1) {
  for (int i = 0; i < f; ++i) {
    malla_dinamica_[i] = SlidingVector<int>(0, c - 1);
  }
}

int TapeSliding::get_valor(std::pair<int, int> coords) const {
  try {
    return malla_dinamica_[coords.second][coords.first];
  } 
  catch (const SVException& e) {
    if (e.get_indice() == coords.second) {
      ExpandirFila(e.get_indice());
    } else {
      ExpandirColumna(e.get_indice());
    }
    return get_valor(coords); // Reintento
  }
}

void TapeSliding::set_valor(std::pair<int, int> coords, int valor) {
  try {
    malla_dinamica_[coords.second][coords.first] = valor;
  } 
  catch (const SVException& e) {
    if (e.get_indice() == coords.second) ExpandirFila(e.get_indice());
    else ExpandirColumna(e.get_indice());
    
    set_valor(coords, valor); // Reintento
  }
}

std::pair<int, int> TapeSliding::CalcularProximaPosicion(std::pair<int, int> deseada, std::pair<int, int> actual, bool& ha_chocado) {
  ha_chocado = false;
  return deseada;
}

void TapeSliding::ExpandirFila(int y_erroneo) const {
  int x_min = malla_dinamica_[malla_dinamica_.get_min()].get_min();
  int x_max = malla_dinamica_[malla_dinamica_.get_min()].get_max();
  SlidingVector<int> fila_nueva(x_min, x_max);

  if (y_erroneo < malla_dinamica_.get_min()) {
    malla_dinamica_.push_front(fila_nueva);
  } else {
    malla_dinamica_.push_back(fila_nueva);
  }
}

void TapeSliding::ExpandirColumna(int x_erroneo) const {
  for (int i = malla_dinamica_.get_min(); i <= malla_dinamica_.get_max(); ++i) {
    if (x_erroneo < malla_dinamica_[i].get_min()) {
      malla_dinamica_[i].push_front(0);
    } else {
      malla_dinamica_[i].push_back(0);
    }
  }
}