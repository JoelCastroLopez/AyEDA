// AUTOR: Joel Castro López 
// FECHA: 20/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Implementación de la clase hija TapeReflective


#include "TapeReflective.h"

std::pair<int, int> TapeReflective::CalcularProximaPosicion(std::pair<int, int> deseada, std::pair<int, int> actual, bool& ha_chocado) {
  // Verificamos si la posición deseada está dentro de los límites
  if (deseada.first >= 0 && deseada.first < columnas_ && deseada.second >= 0 && deseada.second < filas_) {
    ha_chocado = false;
    return deseada;
  } else {
    // Si se sale, bloqueamos el paso y devolvemos la posición actual
    ha_chocado = true; 
    return actual; 
  }
}