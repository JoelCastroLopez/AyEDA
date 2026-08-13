// AUTOR: Joel Castro López 
// FECHA: 20/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Declaración de la clase hija AntCarnivore

#ifndef ANTCARNIVORE_H
#define ANTCARNIVORE_H

#include "Ant.h"

class AntCarnivore : public Ant {
  public:
    // Constructor
    AntCarnivore(std::pair<int, int> coords, Direction dir, std::string reglas, int life) : Ant(coords, dir, reglas, life) { voracity_ = 100; }

    // Getter de voracidad
    int get_voracity() const { return voracity_; }

    // Avanzar para moverse en diagonal
    std::pair<int, int> Avanzar() override; 

    // Método para ejecutar el movimiento
    std::pair<int, int> EjecutarMovimiento(Tape& tablero) override;

    // Método para que las hormigas interactuen entre sí
    void Interactuar(Ant* otra) override;

    // Métodos para imprimir la hormiga bonita y formato entrada
    void Write() override;
    std::string FormatoEntrada() override;

  private:
    int voracity_; // Porcentaje de vida que quita a otras
};

#endif