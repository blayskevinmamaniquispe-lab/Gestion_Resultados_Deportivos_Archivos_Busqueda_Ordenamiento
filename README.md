# ⚽ Gestión de Resultados Deportivos en C++

### Exposición del curso **Estructura de Datos**: Archivos · Búsqueda y Ordenamiento

| | |
|---|---|
| **Estudiante** | Mamani Quispe Blays Kevin (código 256142) |
| **Universidad** | Universidad Nacional del Altiplano – Puno |
| **Escuela** | Ingeniería Estadística e Informática |
| **Docente** | Prof. Fred Torres Cruz |
| **Aplicación** | Gestión de resultados deportivos (partidos y tabla de posiciones) |

---

## 🎬 Videos

| Video | Tema | Código C++ | Presentación | YouTube |
|:---:|---|---|---|---|
| **1** | 📁 Archivos | [`resultados_archivos.cpp`](Video1_Archivos/resultados_archivos.cpp) | [PDF](Video1_Archivos/presentacion/blays_video1.pdf) · [LaTeX](Video1_Archivos/presentacion/blays_video1.tex) | *(enlace del video 1)* |
| **2** | 🔎 Búsqueda y ordenamiento | [`resultados_busqueda_orden.cpp`](Video2_Busqueda_Ordenamiento/resultados_busqueda_orden.cpp) | [PDF](Video2_Busqueda_Ordenamiento/presentacion/blays_video2.pdf) · [LaTeX](Video2_Busqueda_Ordenamiento/presentacion/blays_video2.tex) | *(enlace del video 2)* |

---

## 📂 ¿Qué hay en cada carpeta?

```
📦 Gestion_Resultados_Deportivos_Archivos_Busqueda_Ordenamiento
 ┣ 📂 Video1_Archivos
 ┃ ┣ 📄 resultados_archivos.cpp        ← programa del tema 1
 ┃ ┗ 📂 presentacion
 ┃   ┣ 📄 blays_video1.pdf             ← diapositivas del video 1
 ┃   ┣ 📄 blays_video1.tex             ← código LaTeX (Beamer)
 ┃   ┗ 📂 img                          ← capturas del programa
 ┣ 📂 Video2_Busqueda_Ordenamiento
 ┃ ┣ 📄 resultados_busqueda_orden.cpp  ← programa del tema 2
 ┃ ┗ 📂 presentacion
 ┃   ┣ 📄 blays_video2.pdf             ← diapositivas del video 2
 ┃   ┣ 📄 blays_video2.tex             ← código LaTeX (Beamer)
 ┃   ┗ 📂 img                          ← capturas del programa
 ┗ 📄 README.md
```

---

## 🔗 Cómo se conectan los dos temas

Los dos programas trabajan con **el mismo registro** de un partido:

```cpp
struct Partido {
    int  codigo;
    char local[20];
    int  golesLocal;
    int  golesVisita;
    char visitante[20];
};   // 52 bytes por partido
```

1. **Video 1 – Archivos** 📁
   Guarda los partidos en el archivo binario `partidos.dat`, los lista, busca uno, **corrige un marcador** yendo directo a su posición (`seekp`) y publica los resultados en `resultados.txt`.

2. **Video 2 – Búsqueda y ordenamiento** 🔎
   **Lee el mismo `partidos.dat`** del video 1, agrega la fecha 2 y arma la **tabla de posiciones**:
   - **Búsqueda lineal** → encontrar a cada equipo en la tabla.
   - **Burbuja** → tabla por puntos (desempate por diferencia de goles).
   - **Selección** → equipos de la A a la Z.
   - **Inserción** → partidos ordenados por código.
   - **Búsqueda binaria** → consultar un partido por su código.

---

## ▶️ Cómo ejecutarlo

```bash
# 1) Video 1: crea partidos.dat y resultados.txt
cd Video1_Archivos
g++ -std=c++17 resultados_archivos.cpp -o resultados
./resultados

# 2) Video 2: usa el partidos.dat del video 1
cp partidos.dat ../Video2_Busqueda_Ordenamiento/
cd ../Video2_Busqueda_Ordenamiento
g++ -std=c++17 resultados_busqueda_orden.cpp -o busqueda
./busqueda
```

> En Windows (Dev-C++ o Code::Blocks): ejecuta primero el programa del video 1 y copia el archivo `partidos.dat` a la carpeta del video 2.

---

## 📝 Compilar las presentaciones

Abre la carpeta `presentacion` en Overleaf, TeX Live o MiKTeX y compila con **pdfLaTeX** dos veces (los logos y la carpeta `img` deben estar junto al `.tex`):

```bash
pdflatex blays_video1.tex
pdflatex blays_video1.tex
```
