// AUTOR: Joel Castro López 
// FECHA: 20/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Declaración de la clase hija TapePeriodic

#ifndef TAPEPERIODIC_H
#define TAPEPERIODIC_H

#include "Tape.h"

class TapePeriodic : public Tape {
  public:
    // Usamos el constructor de la clase base
    TapePeriodic(int f, int c, int n) : Tape(f, c, n) {}

    // Mostrar el tipo de tape
    int MostrarTipo() override { return 0; }

    // Método para calcular colisiones y nuevas posiciones para este tipo de tape
    std::pair<int, int> CalcularProximaPosicion(std::pair<int, int> deseada, std::pair<int, int> actual, bool& ha_chocado) override;
};

#endif