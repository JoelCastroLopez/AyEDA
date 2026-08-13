// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Implementación de la clase ant

#include "Ant.h"

// Método de inversión de dirección, para el tablero con rebote
void Ant::InvertirDireccion() {
  switch (direccion_) {
    case Direction::Up:    direccion_ = Direction::Down;  break;
    case Direction::Down:  direccion_ = Direction::Up;    break;
    case Direction::Left:  direccion_ = Direction::Right; break;
    case Direction::Right: direccion_ = Direction::Left;  break;
  }
}

void Ant::GirarIzquierda() {
  switch (direccion_) {
    case Direction::Up: direccion_ = Direction::Left; break;
    case Direction::Down: direccion_ = Direction::Right; break;
    case Direction::Left: direccion_ = Direction::Down; break;
    case Direction::Right: direccion_ = Direction::Up; break;
  }
}

void Ant::GirarDerecha() {
  switch (direccion_) {
    case Direction::Up: direccion_ = Direction::Right; break;
    case Direction::Down: direccion_ = Direction::Left; break;
    case Direction::Left: direccion_ = Direction::Up; break;
    case Direction::Right: direccion_ = Direction::Down; break;
  }
}

char Ant::get_icono_direction() const {
  switch (direccion_) {
    case Direction::Up: return '^';
    case Direction::Down: return 'v';
    case Direction::Left: return '<';
    case Direction::Right: return '>';
    default: return '?';
  }
}