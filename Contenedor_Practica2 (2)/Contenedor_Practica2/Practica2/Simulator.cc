// AUTOR: Joel Castro López 
// FECHA: 02/02/2026 
// EMAIL: alu0101485515@ull.edu.es 
// VERSION: 1.0 
// ASIGNATURA: Algoritmos y Estructuras de Datos Avanzadas
// PRÁCTICA Nº: 1 
// COMENTARIOS: Implementación de la clase simulacion

#include "Simulator.h"

// Constructor parametrizado
Simulator::Simulator(std::string nombre_archivo) {
  // Creación del archivo de entrada
  std::ifstream archivo(nombre_archivo);
  if (!archivo) {
    std::cerr << "Error al abrir el fichero" << std::endl;
    exit(EXIT_FAILURE);
  }

  // Primera linea
  int valor_x, valor_y, num_colores;
  archivo >> valor_y >> valor_x >> num_colores;
  Pair dimensiones_tablero(valor_x, valor_y);
  tablero_.set_colores(num_colores);

  // Comprobación de dimensiones de tablero
  if (dimensiones_tablero.get_valor_x() <= 0 || dimensiones_tablero.get_valor_y() <= 0) {
    std::cout << "El tablero tiene que tener, como mínimo, una fila y una columna" << std::endl;
    exit(EXIT_FAILURE);
  }

  tablero_.set_size(dimensiones_tablero);
  tablero_.Reset_blanco();

  // Esto elimina el '\n' que quedó después de leer 'num_colores'
  archivo.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

  // Segunda linea
  std::string linea_hormigas;
  if (std::getline(archivo, linea_hormigas)) {
    
    // Si la línea está vacía, leemos la siguiente
    if (linea_hormigas.empty() || linea_hormigas == "\r") {
      std::getline(archivo, linea_hormigas);
    }

    std::stringstream ss(linea_hormigas);
    std::string segmento;

    // Nos fijamos en cada información separada por ';'
    while (std::getline(ss, segmento, ';')) {
      std::stringstream ss_hormiga(segmento);
      std::string reglas, dir_str;
      int x_ant, y_ant;
      
      if (ss_hormiga >> reglas >> y_ant >> x_ant >> dir_str) {
        Direction dir_enum = Parse_direction(dir_str[0]); 
        hormigas_.push_back(new AntType(Pair(x_ant, y_ant), dir_enum, reglas));
      }
    }
  }

  // Comprobación de seguridad
  if (hormigas_.empty()) {
    std::cerr << "No se han detectado hormigas en la línea 2 del fichero." << std::endl;
    exit(EXIT_FAILURE);
  }

  // Posiciones en otro color
  int valor_negro_x, valor_negro_y;
  char color;
  while (archivo >> valor_negro_y >> valor_negro_x >> color) {
    Pair coordenada{valor_negro_x, valor_negro_y};
    tablero_.set_valor(coordenada, color);
  }

  Analisis_entrada();
}

// Destructor
Simulator::~Simulator() {
    for (Ant* ant : hormigas_) {
        delete ant;
    }
}

// Método que coloca la hormiga sobre el tablero y comienza la simulación
void Simulator::Comenzar() {
  bool terminar_simulacion{false};
  std::string respuesta;

  // Verifico si las hormigas están mal colocadas al principio
  if (VerificarColisiones() == true) {
    std::cout << "Por favor, inicia la simulación con hormigas que no coincidan en su posición " << std::endl;
    exit(EXIT_FAILURE);
  }

  std::cout << "Simulador de hormiga Langton: " << std::endl << std::endl;

  // Bucle de impresión de tablero actual
  while(!terminar_simulacion) {
    std::cout << "Tablero actual: " << std::endl;

    // Usamos el nuevo método de impresión que ya gestiona todas las hormigas
    MostrarTablero();

    std::cout << std::endl;
    std::cout << "Número de pasos: " << contador_ << std::endl << std::endl;

    // Pregunta por finalizar la simulación
    std::cout << "Escriba [f] o [F] para parar la simulación, cualquier otra cosa para continuarla" << std::endl;
    std::cin >> respuesta;
    if (respuesta == "f" || respuesta == "F") {
      std::cout << "Se ha detenido la simulación en el paso " << contador_ << std::endl;
      break;
    }
    std::cout << "----------------------------" << std::endl << std::endl;

    // Se mueven todas las hormigas
    for (Ant* ant : hormigas_) {
      ant->EjecutarMovimiento(tablero_);
    }
    
    // Verificamos colisiones justo después de moverlas, por si coinciden, he decidido que cuando lleguen a una misma posición se acabe el programa
    if (VerificarColisiones() == true) {
      terminar_simulacion = true;
    }
    
    contador_++;

    // Se mira si una hormiga se ha salido de los límites
    for (Ant* ant : hormigas_) {
      Pair coords = ant->get_coordenadas();
      
      if (coords.get_valor_x() >= tablero_.get_columnas() || coords.get_valor_x() < 0) {
        std::cout << "Una hormiga no puede continuar, se ha salido por el eje X" << std::endl;
        terminar_simulacion = true;
        break; // Con que una se salga, paramos el bucle de hormigas
      }
      if (coords.get_valor_y() >= tablero_.get_filas() || coords.get_valor_y() < 0) {
        std::cout << "Una hormiga no puede continuar, se ha salido por el eje Y" << std::endl;
        terminar_simulacion = true;
        break; // Con que una se salga, paramos el bucle de hormigas
      }
    }
  }

  std::cout << std::endl;
  std::cout << "¿Desea guardar el estado actual de la simulación en un archivo de texto plano?" << std::endl;
  std::cout << "Escriba [s] o [S] para confirmar, cualquier otra cosa para denegar" << std::endl;
  std::cin >> respuesta;
  
  if (respuesta == "s" || respuesta == "S") {
    std::string nombre_archivo;
    std::cout << "Nombre del archivo: ";
    std::cin >> nombre_archivo;
    Guardar_simulacion(nombre_archivo);
  }
}

// Método para crear el archivo con la copia
void Simulator::Guardar_simulacion(std::string nombre_destino) {
    std::ofstream destino(nombre_destino);
    if (!destino) {
      std::cerr << "Error al crear el fichero de guardado" << std::endl;
      return;
    }

    // Dimensiones del tablero y número de colores
    destino << tablero_.get_filas() << " " << tablero_.get_columnas() << " " << tablero_.get_numero_colores() << "\n";

    // Todas las hormigas
    for (int i = 0; i < hormigas_.size(); ++i) {
      Ant* ant = hormigas_[i];
      destino << ant->get_reglas() << " " << ant->get_coordenadas().get_valor_y() << " " << ant->get_coordenadas().get_valor_x() << " " << ant->get_icono_direccion();
        
      if (i < hormigas_.size() - 1) {
        destino << " ; ";
      }
    }

    destino << "\n";

    // Estado actual de los colores del tablero. Solo guardo las celdas que no sean '0'
    for (int y = 0; y < tablero_.get_filas(); y++) {
      for (int x = 0; x < tablero_.get_columnas(); x++) {
        char color = tablero_.get_valor(Pair(x, y));
        if (color != '0') {
          destino << y << " " << x << " " << color << "\n";
        }
      }
    }

    destino.close();
    std::cout << "Simulación guardada con éxito en " << nombre_destino << std::endl;
}

// Método para verificar que la hormiga se encuentre dentro del tablero
void Simulator::Analisis_entrada() {
  int posicion_hormiga{1};

  for (Ant* ant : hormigas_) {
    Pair coords = ant->get_coordenadas();
    
    // Verificamos límites del eje X
    if (coords.get_valor_x() >= tablero_.get_columnas() || coords.get_valor_x() < 0) {
      std::cerr << "Error en el archivo: La hormiga nº" << posicion_hormiga << " está fuera de los límites del eje X (" << coords.get_valor_x() << ")" << std::endl;
      exit(EXIT_FAILURE);
    }
    
    // Verificamos límites del eje Y
    if (coords.get_valor_y() >= tablero_.get_filas() || coords.get_valor_y() < 0) {
      std::cerr << "Error en el archivo: La hormiga nº" << posicion_hormiga << " está fuera de los límites del eje Y (" << coords.get_valor_y() << ")" << std::endl;
      exit(EXIT_FAILURE);
    }

    posicion_hormiga++;
  }
}

// Busca si hay una hormiga en una coordenada específica
int Simulator::Hormiga_en_posicion(int x, int y) const {
  for (size_t i = 0; i < hormigas_.size(); i++) {
    if (hormigas_[i]->get_coordenadas().get_valor_x() == x && hormigas_[i]->get_coordenadas().get_valor_y() == y) {
      return i;
    }
  }
  return -1;
}

// Comprueba si dos hormigas ocupan la misma casilla
bool Simulator::VerificarColisiones() const {
  for (size_t i = 0; i < hormigas_.size(); i++) {
    for (size_t j = i + 1; j < hormigas_.size(); j++) {
      if (hormigas_[i]->get_coordenadas().get_valor_x() == hormigas_[j]->get_coordenadas().get_valor_x() && 
          hormigas_[i]->get_coordenadas().get_valor_y() == hormigas_[j]->get_coordenadas().get_valor_y()) {
        std::cout << "Colisión entre hormiga " << i << " y " << j << std::endl;
        return true;
      }
    }
  }
  return false;
}


void Simulator::MostrarTablero() const {
  int paleta_fondo[] = {15, 0, 1, 2, 3, 4, 5, 6, 208, 13}; // Colores de las celdas

  for (int y = 0; y < tablero_.get_filas(); y++) {
    for (int x = 0; x < tablero_.get_columnas(); x++) {
      std::cout << "|";
      int indice_color = tablero_.get_valor(Pair(x, y)) - '0';
      int id_ant = Hormiga_en_posicion(x, y);

      if (id_ant != -1) {
        // Color de texto dinámico para la hormiga
        int color_texto = (id_ant * 40) % 251 + 20; 
        std::cout << "\033[38;5;" << color_texto << "m" << "\033[48;5;" << paleta_fondo[indice_color] << "m" << hormigas_[id_ant]->get_icono_direccion() << "\033[0m";
      } else {
        std::cout << "\033[48;5;" << paleta_fondo[indice_color] << "m \033[0m";
      }
    }
    std::cout << "|\n";
  }
}