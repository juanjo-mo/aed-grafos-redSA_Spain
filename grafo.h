#ifndef GRAFO_H
#define GRAFO_H

#include <string>
#include <unordered_set>
#include <vector>

struct Grafo {
    int num_nodos = 0;
    int num_aristas = 0;
    // Listas de adyacencia: adj[u] guarda los vecinos del nodo u (índices 0..n-1)
    std::vector<std::vector<int>> adj;
    // id_original[u] devuelve el ID real del Sistema Autónomo en el archivo .txt
    std::vector<int> id_original;
};

struct ResultadoRecorrido {
    int num_componentes = 0;
    int tam_mayor_componente = 0;
    std::vector<int> tamanos_componentes;
    double tiempo_ms = 0.0;
};

struct PuntoCritico {
    int indice = -1;
    int id_as = -1;
    int grado = 0;
    int mayor_fragmento = 0;
    int nodos_desconectados = 0;
    int componentes_extra = 0;
};

struct PuenteCritico {
    int u = -1;
    int v = -1;
    int id_as_u = -1;
    int id_as_v = -1;
    int nodos_separados = 0;
};

struct ResultadoTarjan {
    int num_componentes = 0;
    int num_componentes_biconexas = 0;
    int num_bloques_redundantes = 0;
    int mayor_biconexa_nodos = 0;
    int mayor_biconexa_aristas = 0;
    double tiempo_ms = 0.0;
    std::vector<bool> es_punto_articulacion;
    std::vector<int> nbpp;
    std::vector<int> bajo;
    std::vector<PuntoCritico> puntos_criticos;
    std::vector<PuenteCritico> puentes;
};

struct ResultadoDistancias {
    double saltos_medios = 0.0; // media de saltos entre todos los pares alcanzables
    int saltos_maximos = 0;     // diámetro de la red (máximo salto mínimo)
    double tiempo_ms = 0.0;
};

// Lectura de datos
std::unordered_set<int> cargar_as_pais(const std::string& ruta_org2info,
                                       const std::string& pais = "ES");
Grafo cargar_grafo_as733(const std::string& ruta_archivo,
                         const std::unordered_set<int>* filtro_as = nullptr);

// BPA
void bpa(const Grafo& g, int v, std::vector<bool>& marca, int& tam_componente);
ResultadoRecorrido busqueda_primero_en_anchura(const Grafo& g);
void bpa(const Grafo& g, int v, std::vector<int>& dist); // versión sobrecargada para medir distancias
ResultadoDistancias calcular_distancias(const Grafo& g);

// BPP
void bpp(const Grafo& g, int v, std::vector<bool>& marca, int& tam_componente);
ResultadoRecorrido busqueda_primero_en_profundidad(const Grafo& g);

// Tarjan (puntos de articulación, puentes y componentes biconexas)
ResultadoTarjan ejecutar_tarjan(const Grafo& g);


#endif // GRAFO_H