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
TARGET = practica3

# Lista de archivos fuente
SOURCES = Ant.cc AntCarnivore.cc AntHerbivore.cc Simulator.cc Tape.cc TapePeriodic.cc TapeReflective.cc TapeSliding.cc Tools.cc Cliente.cc

# Dependencias de los archivos fuente
DEPENDENCIES = Ant.h AntCarnivore.h AntHerbivore.h Simulator.h Tape.h TapePeriodic.h TapeReflective.h TapeSliding.h SlidingVector.h SVException.h Tools.h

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
