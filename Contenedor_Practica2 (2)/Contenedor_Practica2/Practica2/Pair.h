// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Inicialización de la clase pair

#ifndef PAIR_H
#define PAIR_H

#include <iostream>
#include <vector>


class Pair {
  public:
    // Constructor
    Pair() {}
    Pair(int valor_x, int valor_y) : valor_x_(valor_x), valor_y_(valor_y) {}

    // Getters
    int get_valor_x() { return valor_x_; }
    int get_valor_y() { return valor_y_; }

    // Setters
    void set_valor_x(int valor_x) { valor_x_ = valor_x; }
    void set_valor_y(int valor_y) { valor_y_ = valor_y; }

  private:
    int valor_x_;
    int valor_y_;
};

#endif