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
TARGET = practica4

# Lista de archivos fuente
SOURCES = tools.cc main.cc

# Dependencias de los archivos fuente
DEPENDENCIES = dispersionFunction.h dynamicSequence.h empleado.h explorationFunction.h fdModule.h fdPseudo.h fdSum.h feDouble.h feLineal.h feQuadratic.h feRedispersion.h hashTable.h nif.h sequence.h staticSequence.h tools.h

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
