// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Inicialización de la clase matriz, reutilizada y modificada de prácticas de la asignatura AyED de primero

#ifndef TAPE_H
#define TAPE_H

#include <iostream>
#include <vector>
#include <algorithm>

class Tape {
  public:
    // Constructor: inicializa dimensiones y reserva memoria para la malla
    Tape(int f, int c, int n) : filas_(f), columnas_(c), numero_colores_(n) { malla_.resize(filas_, std::vector<int>(columnas_, 0)); }

    // Destructor virtual para asegurar limpieza en clases hijas
    virtual ~Tape() {}

    // Getters / Setters
    // Devuelve el color en una coordenada dada
    virtual int get_valor(std::pair<int, int> coords) const { return malla_[coords.second][coords.first]; }

    // Cambia el color en una coordenada dada
    virtual void set_valor(std::pair<int, int> coords, int valor) { malla_[coords.second][coords.first] = valor; }

    // Getters generales
    int get_filas() const { return filas_; }
    int get_columnas() const { return columnas_; }
    int get_numero_colores() const { return numero_colores_; }

    // Método para calcular la siguiente posición
    virtual std::pair<int, int> CalcularProximaPosicion(std::pair<int, int> deseada, std::pair<int, int> actual, bool& ha_chocado) = 0;

    // Pone todo el tablero a color 0
    virtual void Reset_blanco();

    // Mostrar el tipo de tape
    virtual int MostrarTipo() = 0;

    // Método de salida
    virtual void Write(std::ostream& os) const;

    // Métodos de límites a la hora de impresión
    virtual int get_min_f() const { return 0; }
    virtual int get_max_f() const { return filas_ - 1; }
    virtual int get_min_c() const { return 0; }
    virtual int get_max_c() const { return columnas_ - 1; }
  protected:
    std::vector<std::vector<int>> malla_; 
    int filas_;
    int columnas_;
    int numero_colores_;
};

#endif