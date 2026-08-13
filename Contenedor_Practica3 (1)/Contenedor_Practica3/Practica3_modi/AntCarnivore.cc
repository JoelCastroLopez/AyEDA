// AUTOR: Joel Castro López 
// FECHA: 20/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Implementación de la clase hija AntCarnivore

#include "AntCarnivore.h"

// Método para avanzar
std::pair<int, int> AntCarnivore::Avanzar() {
  std::pair<int, int> destino = coordenadas_;
  if (life_time_ > 0) {
    life_time_--;
  }

  // Usaremos la dirección actual para decidir hacia qué cuadrante ir.
  // Ejemplo implementado: 'Direction::Up' será diagonal arriba-derecha. (siempre a la derecha)
  switch (direccion_) {
    case Direction::Up:
      destino.second = (destino.second - 1);
      destino.first = (destino.first + 1);
      break;
    case Direction::Down:
      destino.second = (destino.second + 1);
      destino.first = (destino.first - 1);
      break;
    case Direction::Left:
      destino.second = (destino.second - 1);
      destino.first = (destino.first - 1);
      break;
    case Direction::Right:
      destino.second = (destino.second + 1);
      destino.first = (destino.first + 1);
      break;
  }
  return destino;
}

// Método para ejecutar el movimiento correspondiente
std::pair<int, int> AntCarnivore::EjecutarMovimiento(Tape& tablero)  {
  int indice_color = tablero.get_valor(coordenadas_);
    
  // Lógica de giro estándar
  char regla = reglas_[indice_color];
  if (regla == 'L' || regla == 'I') {
    GirarIzquierda();
  } else if (regla == 'R' || regla == 'D') {
    GirarDerecha();
  }

  // Actualizar tablero y avanzar (diagonal)
  int siguiente_color = (indice_color + 1) % reglas_.size();
  tablero.set_valor(coordenadas_, siguiente_color);
    
  return Avanzar(); 
}

// Método para escribir la hormiga
void AntCarnivore::Write() {
  std::cout << "C-" << reglas_ << ": (" << coordenadas_.first << ", " << coordenadas_.second << ") - LifeTime: " << life_time_ << " - Voracidad:" << voracity_;
}

// Método para que las hormigas interactuen entre sí
void AntCarnivore::Interactuar(Ant* otra) {
  set_life_time(get_life_time() + otra->get_life_time());
  otra->set_life_time(0);
}

std::string AntCarnivore::FormatoEntrada() {
  return "C-";
}