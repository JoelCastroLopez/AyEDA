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

class ExceptionColor : public std::exception {
  public:
    // Constructor que recibe el índice
    ExceptionColor() {}

    const char* what() const noexcept override { return "Colores no coincidentes con las reglas"; }
};

#endif