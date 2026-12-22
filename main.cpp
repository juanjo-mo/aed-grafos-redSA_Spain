#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "grafo.h"

using namespace std;

// Extrae los 4 dígitos del año de un nombre como "lista_adyacencia_2007.txt"
string extraer_fecha(const string& nombre_archivo) {
    for (size_t i = 0; i + 4 <= nombre_archivo.size(); ++i) {
        if (isdigit(static_cast<unsigned char>(nombre_archivo[i])) &&
            isdigit(static_cast<unsigned char>(nombre_archivo[i + 1])) &&
            isdigit(static_cast<unsigned char>(nombre_archivo[i + 2])) &&
            isdigit(static_cast<unsigned char>(nombre_archivo[i + 3]))) {
            return nombre_archivo.substr(i, 4);
        }
    }
    return nombre_archivo;
}

int main() {
    vector<string> archivos = {
        "lista_adyacencia_2007.txt",
        "lista_adyacencia_2011.txt",
        "lista_adyacencia_2017.txt",
        "lista_adyacencia_2022.txt",
        "lista_adyacencia_2026.txt"
    };

    const int REPETICIONES = 20;

    ofstream csv("../resultados/resumen.csv");
    if (!csv.is_open()) {
        cerr << "No se pudo crear ../resultados/resumen.csv" << endl;
        return 1;
    }

    // Cabecera del CSV (una sola vez, fuera del bucle)
    csv << "fecha,nodos,aristas,componentes,mayor_comp,"
           "tiempo_bpa_ms,tiempo_bpp_ms,"
           "puntos_articulacion,puentes,biconexas,tiempo_tarjan_ms,"
           "saltos_medios,saltos_maximos\n";

    for (const string& nombre : archivos) {
        string ruta = "../datos/" + nombre;
        ifstream archivo(ruta);
        if (!archivo.is_open()) {
            cerr << "Error: no se pudo abrir " << ruta << endl;
            continue;
        }

        Grafo g;
        // Traductor: ID real del AS -> índice contiguo (0, 1, 2, ...)
        unordered_map<int, int> mapa_ids;
        auto obtener_indice = [&](int id_real) -> int {
            auto it = mapa_ids.find(id_real);
            if (it != mapa_ids.end()) {
                return it->second;
            }
            int nuevo_indice = g.num_nodos++;
            mapa_ids[id_real] = nuevo_indice;
            g.id_original.push_back(id_real);
            g.adj.emplace_back();
            return nuevo_indice;
        };

        string linea;
        while (getline(archivo, linea)) {
            if (linea.empty()) {
                continue;
            }

            istringstream iss(linea);
            int id_u;
            if (!(iss >> id_u)) {
                continue;
            }

            int u = obtener_indice(id_u);

            int id_v;
            while (iss >> id_v) {
                if (id_u == id_v) {
                    continue;
                }

                int v = obtener_indice(id_v);
                g.adj[u].push_back(v);
                g.adj[v].push_back(u);
            }
        }

        if (g.num_nodos == 0) {
            continue;
        }

        // Garantizar que no haya aristas duplicadas al insertar en ambos sentidos
        long long total_vecinos = 0;
        for (auto& vecinos : g.adj) {
            sort(vecinos.begin(), vecinos.end());
            vecinos.erase(unique(vecinos.begin(), vecinos.end()), vecinos.end());
            total_vecinos += static_cast<long long>(vecinos.size());
        }
        g.num_aristas = static_cast<int>(total_vecinos / 2);

        double suma_bpa = 0.0, suma_bpp = 0.0, suma_tarjan = 0.0;
        ResultadoRecorrido bpa, bpp;
        ResultadoTarjan tarjan;

        for (int r = 0; r < REPETICIONES; ++r) {
            bpa = busqueda_primero_en_anchura(g);
            bpp = busqueda_primero_en_profundidad(g);
            tarjan = ejecutar_tarjan(g);

            suma_bpa += bpa.tiempo_ms;
            suma_bpp += bpp.tiempo_ms;
            suma_tarjan += tarjan.tiempo_ms;
        }

        ResultadoDistancias dist = calcular_distancias(g);
        double media_bpa = suma_bpa / REPETICIONES;
        double media_bpp = suma_bpp / REPETICIONES;
        double media_tarjan = suma_tarjan / REPETICIONES;

        string fecha = extraer_fecha(nombre);

        csv << fecha << ","
            << g.num_nodos << ","
            << g.num_aristas << ","
            << bpa.num_componentes << ","
            << bpa.tam_mayor_componente << ","
            << media_bpa << ","
            << media_bpp << ","
            << tarjan.puntos_criticos.size() << ","
            << tarjan.puentes.size() << ","
            << tarjan.num_componentes_biconexas << ","
            << media_tarjan << ","
            << dist.saltos_medios << ","
            << dist.saltos_maximos << "\n";
    }

    return 0;
}