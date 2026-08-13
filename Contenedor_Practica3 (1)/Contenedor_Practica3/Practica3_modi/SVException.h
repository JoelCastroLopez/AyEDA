// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 3 
// COMENTARIOS: Inicialización de la clase SVException

#ifndef SVEXCEPTION_H
#define SVEXCEPTION_H

#include <exception>

class SVException : public std::exception {
  public:
    // Constructor que recibe el índice
    SVException(int i) : indice_erroneo_(i) {}

    // Getter para que el Tape consulte el valor
    int get_indice() const { return indice_erroneo_; }

    const char* what() const noexcept override { return "Indice fuera de rango: ¡Hay que expandir el SlidingVector!"; }

  private:
    int indice_erroneo_;
};

#endif