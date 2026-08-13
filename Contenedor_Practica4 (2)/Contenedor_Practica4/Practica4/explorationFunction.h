// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 4
// COMENTARIOS: Inicialización de la clase explorationFunction

#ifndef EXPLORATION_FUNCTION_H
#define EXPLORATION_FUNCTION_H

template<class Key>
class ExplorationFunction {
  public:
    virtual ~ExplorationFunction() {}
    // Recibe la clave y el número de intento 'i'
    // Retorna el desplazamiento para la siguiente posición
    virtual unsigned operator()(const Key& k, unsigned i) const = 0;
};

#endif