// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Inicialización de la clase ant

#ifndef ANT_H
#define ANT_H

#include <iostream>
#include <vector>
#include <string>

#include "Pair.h"
#include "Tools.h"
#include "Tape.h"


class Ant {
  public:
    // Constructores
    Ant() {}
    Ant(Pair coordenadas, Direction dir, std::string reglas) : coordenadas_(coordenadas), direccion_(dir), reglas_(reglas) {}

    // Destructor
    virtual ~Ant() {}

    // Método virtual puro: Recibe el tablero por referencia para poder leer y cambiar colores
    virtual void EjecutarMovimiento(Tape& tablero) = 0;

    // Getters
    Pair get_coordenadas() const { return coordenadas_; }
    Direction get_direccion() const { return direccion_; }
    std::string get_reglas() const { return reglas_; }
    char get_icono_direccion() const;

    // Setters
    void set_coordenadas(Pair nuevas_coords) { coordenadas_ = nuevas_coords; }
    void set_direccion(Direction nueva_dir) { direccion_ = nueva_dir; }
    void set_reglas(std::string reglas) { reglas_ = reglas; }

  protected: 
    // Atributos protegidos para que las clases hijas puedan usarlos directamente
    Pair coordenadas_;
    Direction direccion_;
    std::string reglas_; // Cadena tipo "LRRL"

    // Métodos de las clases hijas
    void GirarIzquierda();
    void GirarDerecha();
    void Avanzar(); 
};

#endif