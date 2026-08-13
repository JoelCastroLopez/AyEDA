// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Inicialización de funciones auxiliares del programa

#ifndef TOOLS_H
#define TOOLS_H

#include <iostream>

enum class Direction {Left, Right, Up, Down};

void Usage(int argc, std::string argv1);
Direction Parse_direction(char dir);

#endif