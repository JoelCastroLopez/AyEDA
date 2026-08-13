// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Implementación de la clase ant

#include "Ant.h"

// Traduce la dirección actual al carácter visual
char Ant::get_icono_direccion() const {
  switch (direccion_) {
    case Direction::Left:  return '<';
    case Direction::Right: return '>';
    case Direction::Up:    return '^';
    case Direction::Down:  return 'v';
    default:
      std::cerr << "Error: Dirección no reconocida." << std::endl;
      exit(EXIT_FAILURE);
  }
}

// Gira la hormiga 90 grados a la izquierda
void Ant::GirarIzquierda() {
  if (direccion_ == Direction::Left) {
    direccion_ = Direction::Down;
  } else if (direccion_ == Direction::Right) {
    direccion_ = Direction::Up;
  } else if (direccion_ == Direction::Up) {
    direccion_ = Direction::Left;
  } else if (direccion_ == Direction::Down) {
    direccion_ = Direction::Right;
  }
}

// Gira la hormiga 90 grados a la derecha
void Ant::GirarDerecha() {
  if (direccion_ == Direction::Left) {
    direccion_ = Direction::Up;
  } else if (direccion_ == Direction::Right) {
    direccion_ = Direction::Down;
  } else if (direccion_ == Direction::Up) {
    direccion_ = Direction::Right;
  } else if (direccion_ == Direction::Down) {
    direccion_ = Direction::Left;
  }
}

// Actualiza la posición según la dirección actual
void Ant::Avanzar() {
  int x = coordenadas_.get_valor_x();
  int y = coordenadas_.get_valor_y();

  if (direccion_ == Direction::Left) {
    coordenadas_ = Pair(x - 1, y);
  } else if (direccion_ == Direction::Right) {
    coordenadas_ = Pair(x + 1, y);
  } else if (direccion_ == Direction::Up) {
    coordenadas_ = Pair(x, y - 1);
  } else if (direccion_ == Direction::Down) {
    coordenadas_ = Pair(x, y + 1);
  }
}