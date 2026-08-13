// Universidad de La Laguna
// Escuela Superior de Ingenieria y Tecnologia
// Grado en Ingenieria Informatica
// Asignatura: Algoritmia y estructuras de datos avanzados
// Practica 5: Algoritmos de ordenacion
// Autor: Joel Castro López
// Correo: alu0101485515@ull.edu.es

#include <iostream>
#include <vector>
#include <fstream>
#include <string>

#include "seleccion.h"
#include "burbuja.h"
#include "mergesort.h"
#include "heapsort.h"
#include "shellsort.h"
#include "sequence.h"
#include "sortmethod.h"
#include "nif.h"

int main(int argc, char* argv[]) {
  std::vector<std::string> args(argv + 1, argv + argc);

  // Verificamos que la entrada sea correcta
  if (args.size() < 8) {
    std::cerr << "Error: Numero de argumentos insuficientes" << std::endl;
    std::cerr << "Uso: ./ordenacion -size <s> -ord <m> -init <i> [f] -log [Nivel de log elegido]" << std::endl;
    return 1; 
  }

  // Almacenamos los elementos de la entrada
  std::string Ssize = args[1];
  std::string SOption = args[3]; 
  std::string init = args[5];
  std::string nombre_fichero;
  std::string TLog;
  
  if (init == "file") {
    if (args.size() < 10) { 
      std::cerr << "Error: Faltan argumentos para modo file" << std::endl;
      return 1;
    }
    nombre_fichero = args[6]; 
    TLog = args[8]; 
  } else {
    TLog = args[7];
  }

  // Verificamos errores en el tipo de Log
  if (TLog != "TRACE" && TLog != "DEBUG" && TLog != "INFO" && TLog != "WARN" && TLog != "ERROR" && TLog != "FATAL" && TLog != "NONE") {
    std::cerr << "Error: Tipo de logging incorrecto, escriba uno de los siguientes: TRACE, DEBUG, INFO, WARN, ERROR o FATAL" << std::endl;
    return 0;
  }

  int size = std::stoi(Ssize);
  staticSequence<NIF> sequence(size);

  // Elegimos manera en la que agarrar los datos a ordenar
  if (init == "manual") {
    for (int i = 0; i < size; ++i) {
      long v; 
      std::cout << "Introduce el NIF (" << i + 1 << "/" << size << "): "; 
      std::cin >> v; 
      sequence.insert(NIF(v));
    }
  } else if (init == "random") {
    for(int i = 0; i < size; ++i) {
      sequence.insert(NIF());
    }
  } else if (init == "file") {
    std::ifstream file(nombre_fichero);
    if (!file) {
      std::cerr << "Error abriendo el fichero: " << nombre_fichero << std::endl;
      return 1; 
    }
    for (int i = 0; i < size; ++i) {
      long v; 
      if (!(file >> v)) break;
      sequence.insert(NIF(v));
    }
  }

  std::cout << "Secuencia inicial: "; 
  sequence.print();

  SortMethod<NIF>* sorter = nullptr;

  // El guion pide usar las letras a, b, c, d, e
  char option = SOption[0];

  // Para funcionamiento de la modificación de manera rápida y que me de tiempo, solo cambiaré y usaré lo de los tipos de logs en el SeleccionSort,
  // para el resto si no está el parámetro TRACE lo tomará como que se usa el tipo de log NONE (no hay traza, funcionamiento práctica base)
  bool traza{false};
  if (TLog == "TRACE") {
    traza = true;
  }

  switch (option) {
    case 'a': // Selección
      sorter = new SeleccionSort<NIF>(sequence, size, TLog); 
      break;
    case 'b': // Burbuja
      sorter = new BurbujaSort<NIF>(sequence, size, TLog); 
      break;
    case 'c': // MergeSort
      sorter = new MergeSortMethod<NIF>(sequence, size, TLog); 
      break;
    case 'd': // HeapSort
      sorter = new HeapSortMethod<NIF>(sequence, size, TLog); 
      break;
    case 'e': // Por Incrementos Decrecientes (ShellSort)
      double alpha; 
      std::cout << "Introduce el valor de alpha (0 < alpha < 1): ";
      std::cin >> alpha;
      if (alpha <= 0 || alpha >= 1) {
        std::cerr << "Error: alpha debe estar entre 0 y 1" << std::endl;
        return 1; 
      }
      sorter = new ShellSortMethod<NIF>(sequence, size, TLog, alpha); 
      break;
    default: 
      std::cerr << "Metodo invalido. Use a, b, c, d o e." << std::endl; 
      return 1;
  }

  if (sorter != nullptr) {
    sorter->Sort(); 
    std::cout << "Secuencia final: ";
    sequence.print();
    delete sorter;
  }

  return 0;
}