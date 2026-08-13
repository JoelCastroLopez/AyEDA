// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Inicialización de la clase matriz, reutilizada y modificada de prácticas de la asignatura AyED de primero

#ifndef TAPE_H
#define TAPE_H

#include <iostream>
#include <cassert>
#include <vector>

#include "Pair.h"


class Tape {
 public:
  // Constructores
  Tape () {}
  Tape(Pair dimensiones, int colores); 

  // Validación de límites y colores
  void Existe_coordenada(Pair coordenadas) const;
  void Color_valido(char color) const;

  // Setters
  void set_size(Pair size);
  void set_valor(Pair coordenadas, char valor);
  void set_colores(int colores) { numero_colores_ = colores; }
  
  // Getters
  char get_valor(Pair coordenadas) const;
  int get_columnas() const { return columnas_; }
  int get_filas() const { return filas_; }
  int get_numero_colores() const { return numero_colores_; }

  // Lógica de coloreado
  void Reset_blanco();

  // Visualización
  void Write(std::ostream& os) const;
  friend std::ostream& operator<<(std::ostream& os, const Tape& tape);

 private:
  int filas_, columnas_;
  std::vector<char> datos_;
  int numero_colores_;
  
  // El método de ayuda que antes era de Matrix
  int pos(int fila, int columna) const;
};

#endif
