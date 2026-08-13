// AUTOR: Joel Castro López 
// FECHA: 20/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Declaración de la clase hija TapeReflective

#ifndef TAPEREFLECTIVE_H
#define TAPEREFLECTIVE_H

#include "Tape.h"

class TapeReflective : public Tape {
  public:
    // Usamos el constructor de la clase base
    TapeReflective(int f, int c, int n) : Tape(f, c, n) {}

    // Mostrar el tipo de tape
    int MostrarTipo() override { return 1; }

    // Método para calcular colisiones y nuevas posiciones para este tipo de tape
    std::pair<int, int> CalcularProximaPosicion(std::pair<int, int> deseada, std::pair<int, int> actual, bool& ha_chocado) override;
};

#endif