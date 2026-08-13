// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Inicialización de la clase simulacion

#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>

#include "Tape.h"
#include "Ant.h"
#include "AntHerbivore.h"
#include "AntCarnivore.h"
#include "TapePeriodic.h"
#include "TapeReflective.h"
#include "SVException.h"
#include "ExceptionColor.h"
#include "SlidingVector.h"
#include "TapeSliding.h"

class Simulator {
  public:
    // Constructor
    Simulator(std::string archivo);
 
    // Destructor
    ~Simulator();

    // Simulación
    void Comenzar();
    void Guardar_simulacion(std::string nombre_destino);

    // Comprobación datos en el archivo txt
    void Analisis_entrada(std::pair<int, int> coordenadas, int color);

  private:
    Tape* tablero_;
    std::vector<Ant*> hormigas_;
    int contador_{0};

    // Busca si hay una hormiga en una coordenada específica
    int Hormiga_en_posicion(int x, int y) const; 

    // Comprueba si dos hormigas ocupan la misma casilla
    void VerificarColisiones(); 

    // Imprime el tablero con las hormigas encima
    void MostrarTablero() const;
};

#endif