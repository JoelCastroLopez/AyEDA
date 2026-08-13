#ifndef EMPLEADO_H
#define EMPLEADO_H

#include <iostream>
#include <string>
#include <vector>

class Empleado {
  public:
    // Constructor aleatorio
    Empleado() {
      clave1_ = rand() % 1000;
      clave3_ = rand() % 1000;

      std::string abecedario = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
      clave2_ = ""; 
      for(int i = 0; i < 3; i++) {
        clave2_ += abecedario[rand() % abecedario.length()];
      }
      
      nombre_ = "Empleado_" + std::to_string(clave1_);
      apellidos_ = "Apellido_Test";
      telefono_ = "600000000";
    }

    Empleado(std::string nombre, std::string apellidos, std::string telefono, int clave1, std::string clave2, int clave3) {
      nombre_ = nombre;
      apellidos_ = apellidos;
      telefono_ = telefono;
      clave1_ = clave1;
      clave2_ = clave2;
      clave3_ = clave3;
    }

    // Sumo las tres claves para sacar el long con el que trabajo en el resto de la práctica
    operator long() const {
      long suma_claves = 0;
      
      suma_claves += clave1_;
      suma_claves += clave3_;
      
      for (char caracter : clave2_) {
        suma_claves += static_cast<long>(caracter); 
      }
      
      return suma_claves;
    }

    bool operator==(const Empleado& otro) const {
      return (clave1_ == otro.clave1_ && clave2_ == otro.clave2_ && clave3_ == otro.clave3_);
    }

    // Sobrecarga de salida
    friend std::ostream& operator<<(std::ostream& os, const Empleado& empleado) {
      os << "{Nombre: " << empleado.nombre_ << ", Apellidos: " << empleado.apellidos_ << ", Tlf: " << empleado.telefono_ << " [Claves: " << empleado.clave1_ << "," << empleado.clave2_ << "," << empleado.clave3_ << "]}";
      return os;
    }

  private:
    int clave1_, clave3_;
    std::string nombre_, apellidos_, telefono_, clave2_;
};

#endif