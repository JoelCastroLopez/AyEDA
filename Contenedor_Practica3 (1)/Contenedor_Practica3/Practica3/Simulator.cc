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
  std::ifstream archivo(nombre_archivo);
  if (!archivo) { 
    std::cerr << "Error al abrir el fichero" << std::endl;
    exit(EXIT_FAILURE); 
  }

  // Valores del tape
  int f, c, n, tipo;
  archivo >> f >> c >> n >> tipo;

  if (tipo == 0) {
    tablero_ = new TapePeriodic(f, c, n);
  } else if (tipo == 1) {
    tablero_ = new TapeReflective(f, c, n);
  } else {
    tablero_ = new TapeSliding(f, c, n);
  }

  if (f <= 0 || c <= 0) {
    std::cout << "El tablero tiene que tener, como mínimo, una fila y una columna" << std::endl;
    exit(EXIT_FAILURE);
  }

  archivo.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

  // Análisis de las hormigas, separadas por ';'
  std::string linea;
  if (std::getline(archivo, linea)) {
    std::stringstream ss(linea);
    std::string segmento;
    // Creamos un contador para guardar su id (para guardar cordura al pintar)
    int contador_ids = 0;
    while (std::getline(ss, segmento, ';')) {
      std::stringstream ss_h(segmento);
      std::string id, dir_s;
      int x, y, vida;
      if (ss_h >> id >> y >> x >> vida >> dir_s) {
        Direction direccion = Parse_direction(dir_s[0]);
        std::string reglas = id.substr(2);
        Ant* nueva_hormiga = nullptr;

        if (reglas.size() != n) {
          std::cerr << "El tamaño del string de reglas tiene que ser igual al número de colores del tape" << std::endl;
          exit(EXIT_FAILURE);
        }

        if (id[0] == 'H') {
          nueva_hormiga = new AntHerbivore({x, y}, direccion, reglas, vida);
        } else if (id[0] == 'C') {
          nueva_hormiga = new AntCarnivore({x, y}, direccion, reglas, vida);
        } else {
          std::cerr << "Tipo de hormiga no existente, escriba 'H-' o 'C-' delante de las reglas" << std::endl;
          exit(EXIT_FAILURE); 
        }

        // Metemos la hormiga en el vector de hormigas, con su id único
        if (nueva_hormiga) {
          nueva_hormiga->set_id_fijo(contador_ids++);
          hormigas_.push_back(nueva_hormiga);
        }
      }
    }
  }

  // Línea 3 en adelante: Y X Color(int)
  int py, px, color;
  while (archivo >> py >> px >> color) {
    Analisis_entrada({px, py}, color);
    tablero_->set_valor({px, py}, color);
  }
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

  // Comprobación inicial de colisiones
  VerificarColisiones(); 

  std::cout << "Simulador de hormiga Langton: " << std::endl << std::endl;
  std::cout << "Tablero inicial: " << std::endl;
  MostrarTablero();

  std::cout << std::endl;
  std::cout << "Hormigas iniciales: " << std::endl;
  for (Ant* ant : hormigas_) {
    if (ant->esta_viva()) {
      ant->Write();
      std::cout << std::endl;
    }
  }
  std::cout << std::endl;
  std::cout << "Número de pasos: " << contador_ << std::endl << std::endl;
  contador_++;
  std::cout << "----------------------------" << std::endl << std::endl;

  while(!terminar_simulacion) {
    // Movimiento de las hormigas
    for (Ant* ant : hormigas_) {
      if (ant->esta_viva()) {
        std::pair<int, int> inicial = ant->get_coordenadas();
        std::pair<int, int> deseada = ant->EjecutarMovimiento(*tablero_);
        
        bool ha_chocado = false;
        std::pair<int, int> final = tablero_->CalcularProximaPosicion(deseada, inicial, ha_chocado);
        
        ant->set_coordenadas(final);

        if (ha_chocado) {
          ant->InvertirDireccion();
        }
      }
    }

    // Colisiones (ignorando a las muertas)
    VerificarColisiones();

    // Verificar si quedan hormigas vivas
    bool alguna_viva = false;
    for (Ant* ant : hormigas_) {
      if (ant->esta_viva()) {
        alguna_viva = true;
        break;
      }
    }

    if (!alguna_viva) {
      std::cout << "Todas las hormigas han muerto, simulación terminada." << std::endl;
      break; 
    }

    std::cout << "Tablero actual: " << std::endl;
    MostrarTablero();

    std::cout << std::endl;
    std::cout << "Hormigas actuales: " << std::endl;
    for (Ant* ant : hormigas_) {
      if (ant->esta_viva()) {
        ant->Write();
        std::cout << std::endl;
      }
    }

    std::cout << std::endl;
    std::cout << "Número de pasos: " << contador_ << std::endl << std::endl;

    std::cout << "Escriba [f] o [F] para parar la simulación, cualquier otra cosa para continuarla" << std::endl;
    std::cin >> respuesta;
    if (respuesta == "f" || respuesta == "F") {
      std::cout << "Se ha detenido la simulación en el paso " << contador_ << std::endl;
      break;
    }
    std::cout << "----------------------------" << std::endl << std::endl;
    
    contador_++;
    if (hormigas_.empty()) {
      std::cout << "Todas las hormigas han muerto, simulación terminada" << std::endl;
      terminar_simulacion = true;
    }
  }

  // Bloque de guardado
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

// Comprobación datos en el archivo txt
void Simulator::Analisis_entrada(std::pair<int, int> coordenadas, int color) {
  if (coordenadas.first < 0 || coordenadas.first >= tablero_->get_columnas()) {
    std::cerr << "Coordenada X no válida para empezar el programa (Rango de 0 - " << tablero_->get_columnas() - 1 << ")" << std::endl;
    exit(EXIT_FAILURE);
  }
  if (coordenadas.second < 0 || coordenadas.second >= tablero_->get_filas()) {
    std::cerr << "Coordenada Y no válida para empezar el programa (Rango de 0 - " << tablero_->get_filas() - 1 << ")" << std::endl;
    exit(EXIT_FAILURE);
  }
  if (color < 0 || color > tablero_->get_numero_colores()) {
    std::cerr << "Color no válido (Rango de 0 - " << tablero_->get_numero_colores() - 1 << ")" << std::endl;
    exit(EXIT_FAILURE);
  }
}


// Método para crear el archivo con la copia
void Simulator::Guardar_simulacion(std::string nombre_destino) {
  std::ofstream destino(nombre_destino);
  if (!destino) {
    std::cerr << "Error al crear el fichero de guardado" << std::endl;
    return;
  }

  // Obtenemos los límites reales actuales
  int min_f = tablero_->get_min_f();
  int max_f = tablero_->get_max_f();
  int min_c = tablero_->get_min_c();
  int max_c = tablero_->get_max_c();

  // Calculamos las dimensiones reales del "rectángulo" actual
  int filas_reales = max_f - min_f + 1;
  int columnas_reales = max_c - min_c + 1;

  // Guardamos tipo de tape
  destino << filas_reales << " " << columnas_reales << " " << tablero_->get_numero_colores() << " " << tablero_->MostrarTipo() << std::endl;

  // Filtrar hormigas vivas para el guardado
  std::vector<Ant*> vivas;
  for (Ant* a : hormigas_) {
    if (a->esta_viva()) {
      vivas.push_back(a);
    } 
  }

  // Guardar Hormigas
  for (size_t i = 0; i < vivas.size(); ++i) {
    auto* ant = vivas[i];
    
    // Escribimos los datos de la hormiga
    destino << ant->FormatoEntrada() << ant->get_reglas() << " " << ant->get_coordenadas().second - min_f << " " << ant->get_coordenadas().first - min_c << " " << ant->get_life_time() << " " << ant->get_icono_direction();
    
    // Solo añadimos el ';' si no es la última hormiga
    if (i < vivas.size() - 1) {
      destino << " ; ";
    }
  }
  destino << "\n";

  // Guardar los colores del tablero recorriendo el rango real completo del SlidingVector
  for (int i = min_f; i <= max_f; ++i) {
    for (int j = min_c; j <= max_c; ++j) {
      int color = tablero_->get_valor({j, i});
      if (color != 0) { // Solo guardamos los que no sean el color base
        destino << i - min_f << " " << j - min_c << " " << color << "\n";
      }
    }
  }

  destino.close();
}

// Busca si hay una hormiga en una coordenada específica
int Simulator::Hormiga_en_posicion(int x, int y) const {
  for (size_t i = 0; i < hormigas_.size(); i++) {
    // Solo devolvemos el ID si la hormiga está viva Y está en la posición
    if (hormigas_[i]->esta_viva() && hormigas_[i]->get_coordenadas().first == x && hormigas_[i]->get_coordenadas().second == y) {
      return i;
    }
  }
  return -1;
}

// Comprueba si dos hormigas ocupan la misma casilla
void Simulator::VerificarColisiones() {
  for (size_t i = 0; i < hormigas_.size(); i++) {
    // Si la hormiga atacante ya está muerta, la ignoramos
    if (!hormigas_[i]->esta_viva()) continue;

    for (size_t j = i + 1; j < hormigas_.size(); j++) {
      // Si la hormiga víctima ya está muerta, la ignoramos
      if (!hormigas_[j]->esta_viva()) continue;

      if (hormigas_[i]->get_coordenadas() == hormigas_[j]->get_coordenadas()) {
        std::cout << "Colisión entre hormiga " << i << " y " << j << std::endl;
        hormigas_[j]->Interactuar(hormigas_[i]);
      }
    }
  }
}

// Método para la impresión del estado actual de la simulación
void Simulator::MostrarTablero() const {
  int min_f = tablero_->get_min_f();
  int max_f = tablero_->get_max_f();
  int min_c = tablero_->get_min_c();
  int max_c = tablero_->get_max_c();

  // Ajuste dinámico para forzar los límites a que incluyan las hormigas
  for (Ant* ant : hormigas_) {
    if (ant->esta_viva()) {
      int ay = ant->get_coordenadas().second;
      int ax = ant->get_coordenadas().first;
      if (ay < min_f) min_f = ay;
      if (ay > max_f) max_f = ay;
      if (ax < min_c) min_c = ax;
      if (ax > max_c) max_c = ax;
    }
  }

  for (int i = min_f; i <= max_f; ++i) {
    for (int j = min_c; j <= max_c; ++j) {
      std::cout << "|";
      
      int valor_color = tablero_->get_valor({j, i});
      int id_vector = Hormiga_en_posicion(j, i);

      // Calculamos el color de fondo (para guardar concordancia, el 0 siempre será blanco y el 1 negro)
      int color_fondo;
      if (valor_color == 0) {
        color_fondo = 15;
      } else if (valor_color == 1) {
        color_fondo = 0;
      } else {
        color_fondo = (valor_color * 37) % 231 + 20;
      }

      if (id_vector != -1) {
        // Si hay hormiga, calculamos su color de texto usando su id único
        int color_texto = (hormigas_[id_vector]->get_id_fijo() * 47) % 231 + 20; 
        std::cout << "\033[48;5;" << color_fondo << "m " << "\033[38;5;" << color_texto << "m" << hormigas_[id_vector]->get_icono_direction() << "\033[0m" << "\033[48;5;" << color_fondo << "m \033[0m";
      } else {
        // Si no hay hormiga, solo espacio con color de fondo
        std::cout << "\033[48;5;" << color_fondo << "m   \033[0m";
      }
    }
    std::cout << "|\n";
  }
}
