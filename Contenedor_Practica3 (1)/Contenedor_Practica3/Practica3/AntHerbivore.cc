// AUTOR: Joel Castro López 
// FECHA: 20/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Implementación de la clase hija AntHerbivore

#include "AntHerbivore.h"

// Método para intentar avanzar
std::pair<int, int> AntHerbivore::Avanzar() {
  std::pair<int, int> destino = coordenadas_;
  if (life_time_ > 0) {
    life_time_--; 
  }

  switch (direccion_) {
    case Direction::Up:
      destino.second = (destino.second - 1);
      break;
    case Direction::Down:
      destino.second = (destino.second + 1);
      break;
    case Direction::Left:
      destino.first = (destino.first - 1);
      break;
    case Direction::Right:
      destino.first = (destino.first + 1);
      break;
  }
  return destino;
}

std::pair<int, int> AntHerbivore::EjecutarMovimiento(Tape& tablero) {
  int indice_color = tablero.get_valor(coordenadas_);

  // Ganar vida según el color antes de que cambie 
  life_time_ += indice_color;

  // Lógica de giro
  char regla = reglas_[indice_color];
  if (regla == 'L' || regla == 'I') {
    GirarIzquierda();
  } else if (regla == 'R' || regla == 'D') {
    GirarDerecha();
  }

  // Cambiar color de la celda y avanzar
  int siguiente_color = (indice_color + 1) % reglas_.size();
  tablero.set_valor(coordenadas_, siguiente_color);

  return Avanzar();
}

// Método para escribir la hormiga
void AntHerbivore::Write() {
  std::cout << "H-" << reglas_ << ": (" << coordenadas_.first << ", " << coordenadas_.second << ") - LifeTime: " << life_time_;
}

std::string AntHerbivore::FormatoEntrada() {
  return "H-";
}