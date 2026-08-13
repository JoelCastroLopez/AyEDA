// AUTOR: Joel Castro López 
// FECHA: 20/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Implementación de la clase hija AntType

#include "AntType.h"

void AntType::EjecutarMovimiento(Tape& tablero) {
    // Obtengo el color de la casilla actual
    char color_actual_char = tablero.get_valor(coordenadas_);
    
    // Convertimos el carácter a un índice entero
    int indice_color = color_actual_char - '0';
    
    // Decido el giro según la regla correspondiente a ese color
    char regla = reglas_[indice_color];
    
    if (regla == 'I') {
        GirarIzquierda();
    } else if (regla == 'D') {
        GirarDerecha();
    }
    
    // Calcular el nuevo color que se queda en la casilla
    int numero_de_colores = reglas_.size();
    int siguiente_indice = (indice_color + 1) % numero_de_colores;
    char nuevo_color_char = siguiente_indice + '0';
    
    // Actualizar el tablero con el nuevo color
    tablero.set_valor(coordenadas_, nuevo_color_char);
    
    // Dar el paso hacia adelante
    Avanzar();
}