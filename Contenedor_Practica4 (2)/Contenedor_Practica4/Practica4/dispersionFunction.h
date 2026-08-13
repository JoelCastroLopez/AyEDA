// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 4
// COMENTARIOS: Inicialización de la clase dispersionFunction

#ifndef DISPERSION_FUNCTION_H
#define DISPERSION_FUNCTION_H

template<class Key>
class DispersionFunction {
  public:
    virtual ~DispersionFunction() {}

    //Sobrecarga del operador función.
    virtual unsigned operator()(const Key& k) const = 0; // Método virtual puro
};

#endif