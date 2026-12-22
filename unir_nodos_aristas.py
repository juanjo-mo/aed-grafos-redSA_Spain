import os
import re

# Ruta relativa general: toma la carpeta donde está guardado este script (ej. .../grafos)
ruta_proyecto = os.path.dirname(os.path.abspath(__file__))
base_datos = os.path.join(ruta_proyecto, "datos")
carpeta_nodos = os.path.join(base_datos, "nodos")
carpeta_aristas = os.path.join(base_datos, "aristas")

# Ponlo en True si quieres ignorar los ASN cuyo org_id empieza por "@del-" (presentes en 2007 y 2011)
IGNORAR_ELIMINADOS = False

# 1. Indexar los archivos de nodos por fecha (8 dígitos: AAAAMMDD)
archivos_nodos = {}
for nombre in os.listdir(carpeta_nodos):
    match = re.search(r"(\d{8})", nombre)
    if match:
        fecha = match.group(1)
        archivos_nodos[fecha] = os.path.join(carpeta_nodos, nombre)

# 2. Recorrer los archivos de aristas y emparejarlos con sus nodos
for nombre_arista in os.listdir(carpeta_aristas):
    match = re.search(r"(\d{8})", nombre_arista)
    if not match:
        continue

    fecha = match.group(1)
    if fecha not in archivos_nodos:
        print(f"Aviso: No se encontró archivo de nodos para la fecha {fecha} ({nombre_arista})")
        continue

    ruta_nodos = archivos_nodos[fecha]
    ruta_aristas = os.path.join(carpeta_aristas, nombre_arista)
    anio = fecha[:4]

    nodos_es = set()
    adyacencia = {}

    # Leer nodos de forma robusta para los formatos de 2007, 2011, 2017 y 2022
    en_seccion_aut = False
    with open(ruta_nodos, "r", encoding="utf-8", errors="ignore") as f:
        for linea in f:
            linea = linea.strip()
            if not linea:
                continue

            # Detectar el inicio exacto del bloque de ASN
            if linea.startswith("# format:aut|"):
                en_seccion_aut = True
                continue

            # Saltar comentarios y toda la sección previa de org_id
            if not en_seccion_aut or linea.startswith("#"):
                continue

            partes = linea.split("|")
            # Funciona tanto con 5 columnas (2017) como con 6 columnas (2007, 2011, 2022)
            if len(partes) >= 4 and partes[0].isdigit():
                asn = partes[0]
                org_id = partes[3]

                if IGNORAR_ELIMINADOS and org_id.startswith("@del-"):
                    continue

                nodos_es.add(asn)
                adyacencia[asn] = set()

    # Leer aristas y construir la lista de adyacencia
    with open(ruta_aristas, "r", encoding="utf-8", errors="ignore") as f:
        for linea in f:
            linea = linea.strip()
            if linea.startswith("#") or not linea:
                continue
            partes = linea.split("|")
            if len(partes) >= 2:
                u, v = partes[0], partes[1]
                # Filtrar solo aristas cuyos dos extremos estén en los nodos de ese año
                if u in nodos_es and v in nodos_es:
                    adyacencia[u].add(v)
                    adyacencia[v].add(u)  # Comenta esta línea si el grafo es dirigido

    # Guardar la lista de adyacencia directamente en datos/
    ruta_salida = os.path.join(base_datos, f"lista_adyacencia_{anio}.txt")
    with open(ruta_salida, "w", encoding="utf-8") as out:
        for asn, vecinos in adyacencia.items():
            if vecinos:
                out.write(f"{asn} {' '.join(vecinos)}\n")

    print(f"Creado: {ruta_salida} ({len(nodos_es)} nodos leídos)")