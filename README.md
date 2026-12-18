# Exposición de curso – Estructura de Datos

**Estudiante:** Mamani Quispe Blays Kevin  
**Código:** 256142  
**Universidad Nacional del Altiplano – Puno** · Escuela Profesional de Ingeniería Estadística e Informática  
**Docente:** Prof. Fred Torres Cruz  
**Aplicación asignada:** Gestión de resultados deportivos

| Video | Tema | Código C++ | Presentación (Beamer) | Video en YouTube |
|---|---|---|---|---|
| 1 | Archivos | [`resultados_archivos.cpp`](Exposicion_Curso_Archivos_Busqueda_256142/tema1-archivos/resultados_archivos.cpp) | [`.tex`](Exposicion_Curso_Archivos_Busqueda_256142/tema1-archivos/presentacion/tema1_archivos.tex) · [`.pdf`](Exposicion_Curso_Archivos_Busqueda_256142/tema1-archivos/presentacion/tema1_archivos.pdf) | [enlace del video 1] |
| 2 | Búsqueda y ordenamiento | [`resultados_busqueda_orden.cpp`](Exposicion_Curso_Archivos_Busqueda_256142/tema2-busqueda-ordenamiento/resultados_busqueda_orden.cpp) | [`.tex`](Exposicion_Curso_Archivos_Busqueda_256142/tema2-busqueda-ordenamiento/presentacion/tema2_busqueda_ordenamiento.tex) · [`.pdf`](Exposicion_Curso_Archivos_Busqueda_256142/tema2-busqueda-ordenamiento/presentacion/tema2_busqueda_ordenamiento.pdf) | [enlace del video 2] |

## Desarrollo secuencial sobre la misma aplicación

Ambos temas usan el **mismo registro** `struct Partido` (código, equipo local, goles del local, goles del visitante y equipo visitante; 52 bytes):

1. **Tema 1 – Archivos:** registra los partidos en el archivo binario `partidos.dat`, los lista, busca un partido, corrige un marcador con acceso directo (`seekp`) y publica `resultados.txt`.
2. **Tema 2 – Búsqueda y ordenamiento:** carga los partidos de `partidos.dat` y agrega la fecha 2. Con **búsqueda lineal** arma la tabla de posiciones (`struct Equipo`). Después ordena con **burbuja** (tabla por puntos y diferencia de goles), **selección** (equipos A–Z) e **inserción** (partidos por código), y consulta partidos con **búsqueda binaria**.

## Compilar y ejecutar (en este orden)

```bash
# Tema 1
cd Exposicion_Curso_Archivos_Busqueda_256142/tema1-archivos
g++ -std=c++17 resultados_archivos.cpp -o resultados
./resultados                  # crea partidos.dat y resultados.txt

# Tema 2 (usa el partidos.dat del Tema 1)
cp partidos.dat ../tema2-busqueda-ordenamiento/
cd ../tema2-busqueda-ordenamiento
g++ -std=c++17 resultados_busqueda_orden.cpp -o busqueda
./busqueda
```

## Compilar las presentaciones

Con TeX Live, MiKTeX u Overleaf (pdfLaTeX), compilando dos veces:

```bash
pdflatex tema1_archivos.tex
pdflatex tema1_archivos.tex
```

Todo el trabajo está en la carpeta [`Exposicion_Curso_Archivos_Busqueda_256142`](Exposicion_Curso_Archivos_Busqueda_256142). Los logos de la portada (`logo_unap.png` y `logo_epiei.png`) están junto a cada `.tex`.
