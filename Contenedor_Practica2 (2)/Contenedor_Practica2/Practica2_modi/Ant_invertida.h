#ifndef ANTTYPE_H
#define ANTTYPE_H

#include "Ant.h"


class AntInvertida : public Ant {
  public:
    // Reutilizamos el constructor de la clase base, recibe coordenadas, dirección inicial y la cadena de reglas
    AntInvertida(Pair coordenadas, Direction dir, std::string reglas) : Ant(coordenadas, dir, reglas) {}

    // Destructor
    ~AntInvertida() {}

    // Implementación del método virtual puro
    void EjecutarMovimiento(Tape& tablero) override;
};

#endif