# Universidad de La Laguna
# Escuela Superior de Ingenieria y Tecnologia
# Grado en Ingenieria Informatica
# Asignatura: Computabilidad y Algoritmia
# Curso: 2º
# Practica 4: Expresiones regulares
# Autor: Joel Castro López
# Correo: alu0101485515@ull.edu.es
# Fecha: 6/10/2024
# Archivo: Makefile

# Nombre del archivo de salida
TARGET = practica2

# Lista de archivos fuente
SOURCES = Ant.cc AntType.cc Simulator.cc Tape.cc Tools.cc Cliente.cc

# Dependencias de los archivos fuente
DEPENDENCIES = Ant.h AntType.h Simulator.h Tape.h Tools.h Pair.h

# Opciones de compilación
CXX = g++
CXXFLAGS = -std=c++11

# Regla para compilar el programa
$(TARGET): $(SOURCES) $(DEPENDENCIES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

# Regla para limpiar los archivos generados
clean:
	rm -f $(TARGET) *.o

# Regla por defecto
default: $(TARGET)
