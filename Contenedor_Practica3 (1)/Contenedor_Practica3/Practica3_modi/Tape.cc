// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Implementación de la clase matriz, reutilizada y modificada de prácticas de la asignatura AyED de primero

#include "Tape.h"

void Tape::Reset_blanco() {
  for (auto& fila : malla_) {
    std::fill(fila.begin(), fila.end(), 0);
  }
}

// Método para escribir el tape por separado
void Tape::Write(std::ostream& os) const {
  for (int i = 0; i < filas_; ++i) {
    for (int j = 0; j < columnas_; ++j) {
      int valor_color = malla_[i][j];

      if (valor_color == 0) {
        // El estado 0 lo dejamos siempre como fondo por defecto (o blanco)
        os << "\033[48;5;15m   \033[0m"; 
      } else if (valor_color == 1) {
        // El estado 1 lo dejamos siempre como fondo negro
        os << "\033[48;5;0m   \033[0m"; 
      } else {
        // Multiplicamos por un número primo (p.ej. 37) para que colores consecutivos (1, 2, 3...) den colores visualmente muy distintos.
        int color_ansi = (valor_color * 37) % 231 + 20;
        os << "\033[48;5;" << color_ansi << "m   \033[0m";
      }
    }
    os << "\n";
  }
}