// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 4
// COMENTARIOS: Implementación de las funciones de apoyo

#include "tools.h"

void Usage(int argc) {
  if (argc != 7 && argc != 11) {
    std::cerr << "ERROR: la entrada tiene que ser de esta manera" << std::endl;
    std::cerr << "Uso: ./practica4 -ts <size> -fd <func> -hash <type> [-bs <size>] [-fe <func>]" << std::endl;
    std::cerr << "  -ts: Tamaño de la tabla" << std::endl;
    std::cerr << "  -fd: Función de dispersión (0: Modulo, 1: Suma, 2: Pseudo)" << std::endl;
    std::cerr << "  -hash: Tipo (open, close)" << std::endl;
    std::cerr << "-- A partir de aquí solo son necesarios si se utiliza dispersión cerrada-- " << std::endl;
    std::cerr << "  -bs: Tamaño de bloque" << std::endl;
    std::cerr << "  -fe: Función de exploración (0: Lineal, 1: Cuadratica, 2: Doble, 3: Redispersion)" << std::endl;
    exit(EXIT_FAILURE);
  }
}

// Función template para el menú interactivo (evita duplicación)
template<class Key, class Container>
void MenuInteractivo(HashTable<Key, Container>& tabla, bool& salir) {
  while (!salir) {
    tabla.print();  // Mostrar estado actual de la tabla
    std::cout << std::endl;
    std::cout << "Menú de opciones:" << std::endl;
    std::cout << "1. Insertar Empleado" << std::endl;
    std::cout << "2. Insertar Empleado ALEATORIO" << std::endl;
    std::cout << "3. Buscar Empleado" << std::endl;
    std::cout << "4. Terminar programa" << std::endl;
    std::cout << "Seleccione una opción (1-3): ";
    
    int opcion;
    std::cin >> opcion;
    std::cout << std::endl;
    
    if (opcion == 1) {
      int clave1, clave3;
      std::string nombre, apellidos, telefono, clave2;

      std::cout << "Introduce el Nombre del Empleado a insertar: ";
      std::cin >> nombre;
      std::cout << "Introduce los Apellidos del Empleado a insertar: ";
      std::cin >> apellidos;
      std::cout << "Introduce el Teléfono del Empleado a insertar: ";
      std::cin >> telefono;
      std::cout << "Introduce la Clave 1 del Empleado a insertar: ";
      std::cin >> clave1;
      std::cout << "Introduce el Clave 2 del Empleado a insertar: ";
      std::cin >> clave2;
      std::cout << "Introduce el Clave 3 del Empleado a insertar: ";
      std::cin >> clave3;


      if (clave1 < 100 || clave1 > 999) {
        std::cout << "Error: Las claves deben tener exactamente 3 dígitos, inténtelo de nuevo por favor. (clave 1 falló)" << std::endl;
      } 
      if (clave2.size() != 3) {
        std::cout << "Error: Las claves deben tener exactamente 3 dígitos, inténtelo de nuevo por favor. (clave 2 falló)" << std::endl;
      } 
      if (clave3 < 100 || clave3 > 999) {
        std::cout << "Error: Las claves deben tener exactamente 3 dígitos, inténtelo de nuevo por favor. (clave 3 falló)" << std::endl;
      } 

      Empleado Empleado(nombre, apellidos, telefono, clave1, clave2, clave3);
      tabla.insert(Empleado);
    } else if (opcion == 2) {

      Empleado Empleado;
      tabla.insert(Empleado);

    } else if (opcion == 3) {

      
      
    } else if (opcion == 4) {
      salir = true;
      std::cout << "Programa terminado.";
    } else {
      std::cout << "Opción inválida. Inténtalo de nuevo." << std::endl;
    }
    std::cout << std::endl;
  }
}

void ProcesoTabla(int argc, char* argv[]) {
  // Variables para capturar los argumentos
  unsigned ts, fd_idx, bs, fe_idx;
  std::string hash_type;

  // Captura de los argumentos
  for (int i = 1; i < argc; i++) {
    std::string arg = argv[i];
    if (arg == "-ts") {
      ts = std::stoi(argv[++i]);
    } else if (arg == "-fd") {
      fd_idx = std::stoi(argv[++i]);
    } else if (arg == "-hash") {
      hash_type = argv[++i];
    } else if (arg == "-bs") {
      bs = std::stoi(argv[++i]);
    } else if (arg == "-fe") {
      fe_idx = std::stoi(argv[++i]);
    }
  }

  // Selección de función de dispersión
  DispersionFunction<Empleado>* fd = nullptr;
  if (fd_idx == 0) {
    fd = new fdModule<Empleado>(ts);
  } else if (fd_idx == 1) {
    fd = new fdSum<Empleado>(ts);
  } else if (fd_idx == 2) {
    fd = new fdPseudo<Empleado>(ts);
  } else {
    std::cerr << "Identificador de función de dispersión incorrecto (0: Modulo, 1: Suma, 2: Pseudo)" << std::endl;
    exit(EXIT_FAILURE);
  }

  // Ejecución según el tipo de Hash
  bool salir = false;

  if (hash_type == "open") {
    HashTable<Empleado, dynamicSequence<Empleado>> tabla(ts, *fd);
    MenuInteractivo(tabla, salir);
    
  } else if (hash_type == "close") {
    ExplorationFunction<Empleado>* fe = nullptr;
    if (fe_idx == 0) {
      fe = new feLineal<Empleado>();
    } else if (fe_idx == 1) {
      fe = new feQuadratic<Empleado>();
    } else if (fe_idx == 2) {
      fe = new feDouble<Empleado>(*fd);
    } else if (fe_idx == 3) {
      fe = new feRedispersion<Empleado>();
    } else {
      std::cerr << "Identificador de función de exploración incorrecto (0: Lineal, 1: Cuadratica, 2: Doble, 3: Redispersion)" << std::endl;
      exit(EXIT_FAILURE);
    }

    HashTable<Empleado, staticSequence<Empleado>> tabla(ts, *fd, *fe, bs);
    MenuInteractivo(tabla, salir);

    delete fe;
  } else {
    std::cerr << "Identificador de tipo de tabla incorrecto (open, close)" << std::endl;
    exit(EXIT_FAILURE);
  }

  delete fd;
}