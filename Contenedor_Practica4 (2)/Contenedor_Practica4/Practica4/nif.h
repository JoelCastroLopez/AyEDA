// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 4
// COMENTARIOS: Inicialización de la clase nif

#ifndef NIF_H
#define NIF_H

#include <iostream>
#include <cstdlib>

class nif {
 public:
  // Constructor aleatorio 
  nif() { 
    dni_ = 10000000 + (std::rand() % 90000000);
  }
  
  // Constructor desde long 
  nif(long valor) : dni_(valor) {}

  // Conversión a long para poder hacer "nif % tableSize" 
  operator long() const { 
    return dni_; 
  }

  // Comparación para que la tabla pueda buscar 
  bool operator==(const nif& otro) const { 
    return dni_ == otro.dni_; 
  }

  // Sobrecarga del operador de inserción para imprimir
  friend std::ostream& operator<<(std::ostream& os, const nif& n) {
    os << n.dni_;  // Imprime el dni_ como long
    return os;
  }

  // Sobrecarga del operador de extracción para leer desde std::cin
  friend std::istream& operator>>(std::istream& is, nif& n) {
    is >> n.dni_;  // Lee un long desde la entrada
    return is;
  }

 private:
  long dni_; // El número de 8 dígitos 
};

#endif