// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 4
// COMENTARIOS: Inicialización de las funciones de apoyo

#ifndef TOOLS_H
#define TOOLS_H

#include <iostream>
#include <string>
#include <vector>

#include "nif.h"
#include "hashTable.h"
#include "fdModule.h"
#include "fdSum.h"
#include "fdPseudo.h"
#include "feLineal.h"
#include "feQuadratic.h"
#include "feDouble.h"
#include "feRedispersion.h"
#include "empleado.h"

// Función para mostrar cómo usar el programa
void Usage(int argc);

// Función que inicializa la tabla con los valores y media el menú y las opciones
void ProcesoTabla(int argc, char* argv[]);

#endif