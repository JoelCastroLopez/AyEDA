// AUTOR: Joel Castro López 
// FECHA: 20/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Implementación de la clase hija TapePeriodic


#include "TapePeriodic.h"

std::pair<int, int> TapePeriodic::CalcularProximaPosicion(std::pair<int, int> deseada, std::pair<int, int> actual, bool& ha_chocado) {
  // En este tipo de tablero esta variable será siempre falsa
  ha_chocado = false;

  // Aplicamos el módulo con el tamaño de filas y columna para que devuelva siempre el contrario en caso de salirse
  int x_final = (deseada.first + columnas_) % columnas_;
  int y_final = (deseada.second + filas_) % filas_;

  return {x_final, y_final};
}
