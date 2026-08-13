// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Inicialización de la clase ant

#ifndef ANT_H
#define ANT_H

#include <string>
#include <vector>
#include "Tools.h"
#include "Tape.h"

class Ant { 
  public:
    // Constructor actualizado con tiempo de vida
    Ant(std::pair<int, int> coordenadas, Direction direccion, std::string reglas, int life) : coordenadas_(coordenadas), direccion_(direccion), reglas_(reglas), life_time_(life) {}

    virtual ~Ant() {}

    // Método virtual puro: obliga a las hijas (Herbivore/Carnivore) a implementarlo
    virtual std::pair<int, int> EjecutarMovimiento(Tape& tablero) = 0;

    // Método para que las hormigas interactuen entre sí
    virtual void Interactuar(Ant* otra) = 0;

    // Método de inversión de dirección, para el tablero con rebote
    void InvertirDireccion();

    // Getters y Setters
    std::pair<int, int> get_coordenadas() const { return coordenadas_; }
    void set_coordenadas(std::pair<int, int> coordenadas) { coordenadas_ = coordenadas; }
  
    Direction get_direccion() const { return direccion_; }
    void set_direccion(Direction direccion) { direccion_ = direccion; }
  
    std::string get_reglas() const { return reglas_; }
  
    int get_life_time() const { return life_time_; }
    void set_life_time(int life) { life_time_ = life; }

    int get_id_fijo() const { return id_fijo_; }
    void set_id_fijo(int id) { id_fijo_ = id; }

    // Método para saber si la hormiga está viva
    bool esta_viva() const { return life_time_ > 0; }

    // Métodos de utilidad
    char get_icono_direction() const;
    void GirarIzquierda();
    void GirarDerecha();
  
    // Lo hacemos virtual para que la Carnívora pueda sobrecargarlo a diagonal
    virtual std::pair<int, int> Avanzar() = 0; 

    // Métodos para imprimir la hormiga bonita y formato entrada
    virtual void Write() = 0;
    virtual std::string FormatoEntrada() = 0;
  
  protected:
    std::pair<int, int> coordenadas_;
    Direction direccion_;
    std::string reglas_;
    int life_time_;
    int id_fijo_;
};

#endif