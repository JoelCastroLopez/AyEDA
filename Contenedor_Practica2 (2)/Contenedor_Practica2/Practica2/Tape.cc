// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Implementación de la clase matriz, reutilizada y modificada de prácticas de la asignatura AyED de primero

#include "Tape.h"

// Constructor: Ahora recibe dimensiones y el vector de colores
Tape::Tape(Pair dimensiones, int colores) : columnas_(dimensiones.get_valor_x()), filas_(dimensiones.get_valor_y()), numero_colores_(colores) {
  datos_.assign(filas_ * columnas_, 0); // Inicializa todo a color 0 (blanco)
}

// Validación de límites
void Tape::Existe_coordenada(Pair coordenadas) const {
  if (coordenadas.get_valor_x() < 0 || coordenadas.get_valor_x() >= columnas_) {
    std::cerr << "Error: Coordenada X (" << coordenadas.get_valor_x() << ") fuera de límites." << std::endl;
    exit(EXIT_FAILURE);
  }
  if (coordenadas.get_valor_y() < 0 || coordenadas.get_valor_y() >= filas_) {
    std::cerr << "Error: Coordenada Y (" << coordenadas.get_valor_y() << ") fuera de límites." << std::endl;
    exit(EXIT_FAILURE);
  }
}

// Validación de colores
void Tape::Color_valido(char color) const {
  int valor_color = color - '0';
  if (valor_color >= numero_colores_ || valor_color < 0) {
    std::cerr << "El número del color a introducir (" << valor_color << ") es inválido. El rango permitido es [0, " << numero_colores_ - 1 << "]." << std::endl;
    exit(EXIT_FAILURE);
  }
}

// Getter
char Tape::get_valor(Pair coordenadas) const {
  Existe_coordenada(coordenadas);
  return datos_[pos(coordenadas.get_valor_y(), coordenadas.get_valor_x())];
}

// Setter
void Tape::set_valor(Pair coordenadas, char valor) {
  Existe_coordenada(coordenadas);
  Color_valido(valor);
  datos_[pos(coordenadas.get_valor_y(), coordenadas.get_valor_x())] = valor;
}

// Método para cambiar el tamaño
void Tape::set_size(Pair size) {
  columnas_ = size.get_valor_x();
  filas_ = size.get_valor_y();
  datos_.assign(filas_ * columnas_, '0');
}

// Lógica de colores
void Tape::Reset_blanco() {
  std::fill(datos_.begin(), datos_.end(), '0');
}

// Visualización con valores ANSI
void Tape::Write(std::ostream& os) const {
    // Paleta de 10 colores ANSI seleccionados para que contrasten mucho entre sí
    int paleta_ansi[] = {15, 0, 1, 2, 3, 4, 5, 6, 208, 13};

    for (int i = 0; i < filas_; ++i) {
        for (int j = 0; j < columnas_; ++j) {
            // Obtenemos el índice del color (carácter '0'-'9' -> entero 0-9)
            int indice_color = datos_[pos(i, j)] - '0';

            // Seguridad por si el valor no está en el rango esperado
            if (indice_color < 0 || indice_color > 9) indice_color = 0;
            int color_ansi = paleta_ansi[indice_color];

            // Aplicamos color de fondo
            os << "\033[48;5;" << color_ansi << "m  \033[0m";
        }
        // Cerramos la última celda de la fila y saltamos de línea
        os << "\n";
    }
}


// Sobrecarga del operador <<
std::ostream& operator<<(std::ostream& os, const Tape& tape) {
  tape.Write(os);
  return os;
}

// Función auxiliar para calcular el índice en el vector lineal
int Tape::pos(int fila, int columna) const {
  return fila * columnas_ + columna;
}