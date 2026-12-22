# Análisis de la red de Sistemas Autónomos (AS) de España (2007–2026)

Proyecto de la actividad **T4 (Grafos)** de **Algoritmos y Estructuras de Datos I** (Grado en Ingeniería Informática, Universidad de Murcia — Grupo 2.2).

**Autores:**
- Juan José Martínez Ortega
- Jose Manuel Nina Cuaquira

---

## Descripción

Estudio de la evolución estructural, conectividad, distancias mínimas y fragilidad de la red de Sistemas Autónomos (AS) de Internet en **España** a partir de cinco instantáneas temporales del dataset **CAIDA — AS Relationships** (filtrados a datos de España, años **2007, 2011, 2017, 2022 y 2026**.

La red se modela como un **grafo no dirigido y no ponderado** mediante **listas de adyacencia** en C++:
- **Nodos:** Sistemas Autónomos (AS).
- **Aristas:** enlaces directos entre dos AS españoles.

## Algoritmos implementados

- **BPA (BFS — Búsqueda Primero en Anchura):** cálculo de componentes conexas, tamaño de la componente gigante y comparación de tiempos.
  - Incluye una **sobrecarga** `bpa(g, v, dist)` para obtener las distancias mínimas en saltos (saltos medios y diámetro máximo) lanzándola desde cada nodo.
- **BPP (DFS — Búsqueda Primero en Profundidad):** cálculo recursivo de componentes conexas para validar y comparar tiempos frente a BPA.
- **Tarjan:** detección en una sola pasada de **puntos de articulación (AP)**, **puentes** (enlaces sin ruta alternativa) y **componentes biconexas**.

## Estructura del repositorio

```text
├── datos/                  # Listas de adyacencia filtradas de España (2007–2026)
├── datos_sin_procesar/     # Archivos originales descargados de CAIDA
├── resultados/             # resumen.csv con las métricas obtenidas
├── grafo.h                 # Estructuras y declaraciones de los algoritmos
├── grafo.cpp               # Implementación de BPA, BPP, Tarjan y distancias
├── main.cpp                # Lectura de archivos, benchmarking (20 reps) y exportación CSV
└── unir_nodos_aristas.py   # Script auxiliar de preprocesamiento de datos
```

## Requisitos

- Compilador C++: g++ con soporte para C++17 (por ejemplo, GCC 8+ en Linux/WSL o MinGW en Windows).
- Python 3: para ejecutar el script de preprocesamiento (unir_nodos_aristas.py).

## Instalacion y uso

0. Instalar el proyecto y eliminar el contenido de resultados/ y los archivos `lista_adyacencia_*.txt` dentro de `datos/` (manteniendo las subcarpetas `datos/nodos/` y `datos/aristas/`, con sus archivos en el caso de querer usar los mismos datos del proyecto).
*(La carpeta `datos_sin_procesar/` no es necesaria para ejecutar el proyecto).*
2. Dentro de la carpeta del proyecto, ejecuta:
```bash
2. Dentro de la carpeta del proyecto ejecutar:
```bash
python3 unir_nodos_aristas.py
```
Con esto obtenemos las listas de aydacencia necesarias para el programa.
3. Compila y ejecuta el programa en C++:
```bash
g++ -std=c++17 -O2 main.cpp grafo.cpp -o grafos
./grafos
```
Al finalizar, los resultados quedarán guardados en resultados/resumen.csv.
