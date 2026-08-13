# Universidad de La Laguna
# Escuela Superior de Ingenieria y Tecnologia
# Grado en Ingenieria Informatica
# Asignatura: Algoritmia y estructuras de datos avanzados
# Curso: 2º
# Practica 1: Representacion de numeros grandes
# Autor: Joel Castro López
# Correo: alu0101485515@ull.edu.es
# Fecha: 
# Archivo: Makefile

# Nombre del archivo de salida
TARGET = ordenacion

# Lista de archivos fuente(.cc)
SOURCES = cliente.cc

# Dependencias de los archivos fuente 
DEPENDENCIES = heapsort.h nif.h seleccion.h burbuja.h mergesort.h sequence.h shellsort.h sortmethod.h

# Opciones de compilación
CXX = g++
CXXFLAGS = -std=c++17

# Regla para compilar el programa
$(TARGET): $(SOURCES) $(DEPENDENCIES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

# Regla para limpiar los archivos generados
clean:
	rm -f $(TARGET) *.o

# Regla por defecto
default: $(TARGET)
