// AUTOR: Joel Castro López 
// FECHA: 20/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Declaración de la clase hija AntType

#ifndef ANTTYPE_H
#define ANTTYPE_H

#include "Ant.h"


class AntType : public Ant {
  public:
    // Reutilizamos el constructor de la clase base, recibe coordenadas, dirección inicial y la cadena de reglas
    AntType(Pair coordenadas, Direction dir, std::string reglas) : Ant(coordenadas, dir, reglas) {}

    // Destructor
    ~AntType() {}

    // Implementación del método virtual puro
    void EjecutarMovimiento(Tape& tablero) override;
};

#endif