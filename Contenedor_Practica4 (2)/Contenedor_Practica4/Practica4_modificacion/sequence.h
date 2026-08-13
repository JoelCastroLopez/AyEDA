// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 4
// COMENTARIOS: Inicialización de la clase sequence

#ifndef SEQUENCE_H
#define SEQUENCE_H

template<class Key>
class Sequence {
  public:
    virtual ~Sequence() {}
    // Método que busca el valor de clave k
    virtual bool search(const Key& k) const = 0;
    // Método que inserta el valor de clave k
    virtual bool insert(const Key& k) = 0;
    // Método para imprimir el contenido del contenedor
    virtual void print() const = 0;
};

#endif