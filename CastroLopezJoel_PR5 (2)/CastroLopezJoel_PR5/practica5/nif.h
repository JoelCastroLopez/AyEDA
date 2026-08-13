// Universidad de La Laguna
// Escuela Superior de Ingenieria y Tecnologia
// Grado en Ingenieria Informatica
// Asignatura: Algoritmia y estructuras de datos avanzados
// Practica 5: Busqueda por dispersion
// Autor: Joel Castro López
// Correo: alu0101485515@ull.edu.es

#ifndef NIF_H
#define NIF_H

#include <iostream>
#include <cstdlib>  
#include <ctime>    
#include <random>

class NIF {
 public:
  // Constructor por defecto: genera un NIF aleatorio (se mantiene igual)
  NIF() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(10000000, 99999999);
    numero_ = distrib(gen);
  }
  
  // Constructor desde un entero largo
  NIF(long numero) {
    numero_ = numero;
  }
  
  // Sobrecarga del operador de conversión a `long` (ya lo tenías)
  operator long() const {
    return numero_;
  }

  // --- OPERADORES NECESARIOS PARA ORDENACIÓN (Punto 5 notas impl.) ---
  
  bool operator<(const NIF& otro) const {
    return numero_ < otro.numero_;
  }

  bool operator>(const NIF& otro) const {
    return numero_ > otro.numero_;
  }

  bool operator<=(const NIF& otro) const {
    return numero_ <= otro.numero_;
  }

  bool operator>=(const NIF& otro) const {
    return numero_ >= otro.numero_;
  }

  bool operator==(const NIF& otro) const {
    return numero_ == otro.numero_;
  }

  bool operator!=(const NIF& otro) const {
    return numero_ != otro.numero_;
  }

  // Para poder imprimir la secuencia con sequence.print()
  friend std::ostream& operator<<(std::ostream& os, const NIF& nif) {
    os << nif.numero_;
    return os;
  }

 private:
  long numero_;
};

#endif
