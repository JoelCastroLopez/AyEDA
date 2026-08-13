#include "Ant_invertida.h"

void AntInvertida::EjecutarMovimiento(Tape& tablero) {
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
    
    bool flag_invertida = false;

    // Calcular el nuevo color que se queda en la casilla
    int numero_de_colores = reglas_.size();
    if (indice_color == 0) {
      int siguiente_indice = (indice_color - 1);
      char nuevo_color_char = siguiente_indice + '0';

      flag_invertida = true;
      // Actualizar el tablero con el nuevo color
      tablero.set_valor(coordenadas_, nuevo_color_char);
    } else if (indice_color == (numero_de_colores - 1)) {



    } else {
      int siguiente_indice = (indice_color - 1);
      char nuevo_color_char = siguiente_indice + '0';

      // Actualizar el tablero con el nuevo color
      tablero.set_valor(coordenadas_, nuevo_color_char);
    }
    
    // Dar el paso hacia adelante
    Avanzar();
}