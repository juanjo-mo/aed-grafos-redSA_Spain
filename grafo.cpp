#include "grafo.h"

#include <algorithm>
#include <chrono>
#include <functional>
#include <queue>
#include <stack>
#include <utility>

using namespace std;

void bpa(const Grafo& g, int v, vector<bool>& marca, int& tam_componente) {
    queue<int> C;
    int x, y;

    marca[v] = true; // marca[v] := visitado
    ++tam_componente;
    C.push(v); // InsertaCola(v, C)

    while (!C.empty()) { // mientras NOT EsVacíaCola(C) hacer
        x = C.front();   // x := FrenteCola(C)
        C.pop();         // SuprimirCola(C)

        for (int vecino : g.adj[x]) { // para cada nodo y adyacente a x hacer
            y = vecino;
            if (!marca[y]) {          // si marca[y] == noVisitado entonces
                marca[y] = true;      // marca[y] := visitado
                ++tam_componente;
                C.push(y);            // InsertaCola(y, C)
            }
        }
    }
}

void bpa(const Grafo& g, int v, vector<int>& dist) {
    queue<int> C;
    int x, y;

    dist[v] = 0;
    C.push(v);

    while (!C.empty()) {
        x = C.front();
        C.pop();

        for (int vecino : g.adj[x]) {
            y = vecino;
            if (dist[y] == -1) {
                dist[y] = dist[x] + 1;
                C.push(y);
            }
        }
    }
}

ResultadoRecorrido busqueda_primero_en_anchura(const Grafo& g) {
    ResultadoRecorrido resultado;
    if (g.num_nodos == 0) {
        return resultado;
    }

    auto inicio = chrono::steady_clock::now();

    vector<bool> marca(g.num_nodos, false); // BorraMarcas

    for (int v = 0; v < g.num_nodos; ++v) { // para v := 0 hasta n-1 hacer
        if (!marca[v]) {                    // si marca[v] == noVisitado entonces
            int tam_componente = 0;
            bpa(g, v, marca, tam_componente);

            resultado.tamanos_componentes.push_back(tam_componente);
            resultado.tam_mayor_componente = max(resultado.tam_mayor_componente, tam_componente);
            ++resultado.num_componentes;
        }
    }

    auto fin = chrono::steady_clock::now();
    resultado.tiempo_ms = chrono::duration<double, milli>(fin - inicio).count();

    sort(resultado.tamanos_componentes.begin(), resultado.tamanos_componentes.end(), greater<int>());

    return resultado;
}

ResultadoDistancias calcular_distancias(const Grafo& g) {
    ResultadoDistancias resultado;
    int n = g.num_nodos;
    if (n <= 1) {
        return resultado;
    }

    auto inicio = chrono::steady_clock::now();

    vector<int> dist(n);
    long long suma_distancias = 0;
    long long num_pares = 0;

    for (int v = 0; v < n; ++v) {
        dist.assign(n, -1);
        bpa(g, v, dist);

        for (int y = 0; y < n; ++y) {
            if (dist[y] > 0) {
                suma_distancias += dist[y];
                ++num_pares;
                if (dist[y] > resultado.saltos_maximos) {
                    resultado.saltos_maximos = dist[y];
                }
            }
        }
    }

    if (num_pares > 0) {
        resultado.saltos_medios = static_cast<double>(suma_distancias) / num_pares;
    }

    auto fin = chrono::steady_clock::now();
    resultado.tiempo_ms = chrono::duration<double, milli>(fin - inicio).count();

    return resultado;
}


void bpp(const Grafo& g, int v, vector<bool>& marca, int& tam_componente) {
    int w;

    marca[v] = true; // marca[v] := visitado
    ++tam_componente;

    for (int vecino : g.adj[v]) { // para cada nodo w adyacente a v hacer
        w = vecino;
        if (!marca[w]) {          // si marca[w] == noVisitado entonces
            bpp(g, w, marca, tam_componente);
        }
    }
}

ResultadoRecorrido busqueda_primero_en_profundidad(const Grafo& g) {
    ResultadoRecorrido resultado;
    if (g.num_nodos == 0) {
        return resultado;
    }

    auto inicio = chrono::steady_clock::now();

    vector<bool> marca(g.num_nodos, false); // BorraMarcas

    for (int v = 0; v < g.num_nodos; ++v) { // para v := 0 hasta n-1 hacer
        if (!marca[v]) {                    // si marca[v] == noVisitado entonces
            int tam_componente = 0;
            bpp(g, v, marca, tam_componente);

            resultado.tamanos_componentes.push_back(tam_componente);
            resultado.tam_mayor_componente = max(resultado.tam_mayor_componente, tam_componente);
            ++resultado.num_componentes;
        }
    }

    auto fin = chrono::steady_clock::now();
    resultado.tiempo_ms = chrono::duration<double, milli>(fin - inicio).count();

    sort(resultado.tamanos_componentes.begin(), resultado.tamanos_componentes.end(), greater<int>());

    return resultado;
}

// Estructuras auxiliares internas para las extensiones de Tarjan
struct ExtensionesTarjan {
    ResultadoTarjan& res;
    vector<int> subarbol;
    vector<int> num_desprendidos;
    vector<int> suma_desprendidos;
    vector<int> max_desprendido;
    vector<int> ap_componente;
    vector<PuenteCritico> puentes_componente;
    stack<pair<int, int>> pila_aristas;
    vector<int> marca_bc;
    int id_bc = 0;

    ExtensionesTarjan(int n, ResultadoTarjan& r)
        : res(r),
          subarbol(n, 0),
          num_desprendidos(n, 0),
          suma_desprendidos(n, 0),
          max_desprendido(n, 0),
          marca_bc(n, 0) {}
};

void tarjan_articulacion(const Grafo& g, int v, vector<bool>& marca,
                         vector<int>& nbpp, vector<int>& bajo,
                         vector<int>& padre, int& contador,
                         ExtensionesTarjan& ext) {
    int w;
    int hijos = 0;

    marca[v] = true;      // marca[v] := visitado
    nbpp[v] = ++contador; // orden de descubrimiento en BPP
    bajo[v] = nbpp[v];    // inicialmente bajo[v] := nbpp[v]
    ext.subarbol[v] = 1;  // [Extensión impacto]

    for (int vecino : g.adj[v]) { // para cada nodo w adyacente a v hacer
        w = vecino;

        if (!marca[w]) { // si marca[w] == noVisitado (arco de árbol)
            padre[w] = v;
            ++hijos;

            ext.pila_aristas.push({v, w});
            tarjan_articulacion(g, w, marca, nbpp, bajo, padre, contador, ext);

            bajo[v] = min(bajo[v], bajo[w]);
            ext.subarbol[v] += ext.subarbol[w];

            if ((padre[v] == -1 && hijos >= 2) ||
                (padre[v] != -1 && bajo[w] >= nbpp[v])) {
                if (!ext.res.es_punto_articulacion[v]) {
                    ext.res.es_punto_articulacion[v] = true;
                    ext.ap_componente.push_back(v);
                }
            }

            if (bajo[w] >= nbpp[v]) {
                ++ext.num_desprendidos[v];
                ext.suma_desprendidos[v] += ext.subarbol[w];
                ext.max_desprendido[v] = max(ext.max_desprendido[v], ext.subarbol[w]);

                int aristas_bc = 0;
                int nodos_bc = 0;
                ++ext.id_bc;
                while (true) {
                    pair<int, int> arista = ext.pila_aristas.top();
                    ext.pila_aristas.pop();
                    ++aristas_bc;
                    if (ext.marca_bc[arista.first] != ext.id_bc) {
                        ext.marca_bc[arista.first] = ext.id_bc;
                        ++nodos_bc;
                    }
                    if (ext.marca_bc[arista.second] != ext.id_bc) {
                        ext.marca_bc[arista.second] = ext.id_bc;
                        ++nodos_bc;
                    }
                    if (arista.first == v && arista.second == w) {
                        break;
                    }
                }
                ++ext.res.num_componentes_biconexas;
                if (nodos_bc >= 3) {
                    ++ext.res.num_bloques_redundantes;
                }
                if (nodos_bc > ext.res.mayor_biconexa_nodos ||
                    (nodos_bc == ext.res.mayor_biconexa_nodos &&
                     aristas_bc > ext.res.mayor_biconexa_aristas)) {
                    ext.res.mayor_biconexa_nodos = nodos_bc;
                    ext.res.mayor_biconexa_aristas = aristas_bc;
                }
            }

            if (bajo[w] > nbpp[v]) {
                PuenteCritico p;
                p.u = v;
                p.v = w;
                p.id_as_u = g.id_original[v];
                p.id_as_v = g.id_original[w];
                p.nodos_separados = ext.subarbol[w];
                ext.puentes_componente.push_back(p);
            }
        } else if (w != padre[v]) {
            if (nbpp[w] < nbpp[v]) {
                ext.pila_aristas.push({v, w});
            }
            bajo[v] = min(bajo[v], nbpp[w]);
        }
    }
}

// - Procedimiento general de Tarjan sobre todas las componentes conexas
ResultadoTarjan ejecutar_tarjan(const Grafo& g) {
    ResultadoTarjan res;
    int n = g.num_nodos;
    if (n == 0) {
        return res;
    }

    auto inicio = chrono::steady_clock::now();

    vector<bool> marca(n, false);
    vector<int> nbpp(n, 0);
    vector<int> bajo(n, 0);
    vector<int> padre(n, -1);
    int contador = 0;

    res.es_punto_articulacion.assign(n, false);
    ExtensionesTarjan ext(n, res);

    for (int v = 0; v < n; ++v) {
        if (!marca[v]) {
            int inicio_comp = contador;
            ext.ap_componente.clear();
            ext.puentes_componente.clear();

            tarjan_articulacion(g, v, marca, nbpp, bajo, padre, contador, ext);

            int tam_comp = contador - inicio_comp;
            ++res.num_componentes;

            for (int ap : ext.ap_componente) {
                int restante = tam_comp - 1 - ext.suma_desprendidos[ap];
                int fragmentos = ext.num_desprendidos[ap] + (restante > 0 ? 1 : 0);
                int mayor_frag = max(ext.max_desprendido[ap], restante);

                PuntoCritico pc;
                pc.indice = ap;
                pc.id_as = g.id_original[ap];
                pc.grado = static_cast<int>(g.adj[ap].size());
                pc.mayor_fragmento = mayor_frag;
                pc.nodos_desconectados = (tam_comp - 1) - mayor_frag;
                pc.componentes_extra = fragmentos - 1;
                res.puntos_criticos.push_back(pc);
            }

            for (auto& p : ext.puentes_componente) {
                p.nodos_separados = min(p.nodos_separados, tam_comp - p.nodos_separados);
                res.puentes.push_back(p);
            }
        }
    }

    auto fin = chrono::steady_clock::now();
    res.tiempo_ms = chrono::duration<double, milli>(fin - inicio).count();

    res.nbpp = move(nbpp);
    res.bajo = move(bajo);

    sort(res.puntos_criticos.begin(), res.puntos_criticos.end(),
         [](const PuntoCritico& a, const PuntoCritico& b) {
             if (a.nodos_desconectados != b.nodos_desconectados) {
                 return a.nodos_desconectados > b.nodos_desconectados;
             }
             if (a.componentes_extra != b.componentes_extra) {
                 return a.componentes_extra > b.componentes_extra;
             }
             return a.grado > b.grado;
         });

    sort(res.puentes.begin(), res.puentes.end(),
         [](const PuenteCritico& a, const PuenteCritico& b) {
             return a.nodos_separados > b.nodos_separados;
         });

    return res;
}