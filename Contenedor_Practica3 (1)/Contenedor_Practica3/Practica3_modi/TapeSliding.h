// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 3 
// COMENTARIOS: Inicialización de la clase TapeSliding

#ifndef TAPESLIDING_H
#define TAPESLIDING_H

#include "Tape.h"
#include "SlidingVector.h"

class TapeSliding : public Tape {
  public:
    // Constructor
    TapeSliding(int f, int c, int n);

    // Destructor
    ~TapeSliding() {}

    // Getters y Setters
    int get_valor(std::pair<int, int> coords) const override;
    void set_valor(std::pair<int, int> coords, int valor) override;

    // Devuelve el tipo de tape
    int MostrarTipo() override { return 2; }

    // En tablero infinito la hormiga siempre avanza, mientras el tablero se adapta
    std::pair<int, int> CalcularProximaPosicion(std::pair<int, int> deseada, std::pair<int, int> actual, bool& ha_chocado) override;

    // Métodos para saber los límites al escribir el tape
    int get_min_f() const override { return malla_dinamica_.get_min(); }
    int get_max_f() const override { return malla_dinamica_.get_max(); }
    int get_min_c() const override { return malla_dinamica_[get_min_f()].get_min(); }
    int get_max_c() const override { return malla_dinamica_[get_min_f()].get_max(); }
  private:
    mutable SlidingVector<SlidingVector<int>> malla_dinamica_;

    // Métodos de expansión del vector
    void ExpandirFila(int y_erroneo) const;
    void ExpandirColumna(int x_erroneo) const;
};

#endif