// =============================================================
//  TEMA 2: BUSQUEDA Y ORDENAMIENTO EN C++
//  Aplicacion: Gestion de resultados deportivos (continua Tema 1)
//  Mamani Quispe Blays Kevin - Codigo 256142
// =============================================================
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
using namespace std;

struct Partido {            // mismo registro del Tema 1
    int  codigo;
    char local[20];
    int  golesLocal;
    int  golesVisita;
    char visitante[20];
};

struct Equipo {             // una fila de la tabla de posiciones
    char nombre[20];
    int  pj, pg, pe, pp, gf, gc, pts;
};

const char* ARCH_BIN = "partidos.dat";   // creado en el Tema 1
const int   MAX = 100;

int dif(const Equipo& e) { return e.gf - e.gc; }

void mostrarPartido(const Partido& p) {
    cout << left << setw(5) << p.codigo << setw(19) << p.local
         << p.golesLocal << " - " << p.golesVisita << "  "
         << p.visitante << "\n";
}

void mostrarTabla(Equipo t[], int m) {
    cout << left << setw(18) << "Equipo"
         << " PJ PG PE PP GF GC DIF PTS\n";
    for (int i = 0; i < m; i++)
        cout << left << setw(18) << t[i].nombre << right
             << setw(3) << t[i].pj << setw(3) << t[i].pg
             << setw(3) << t[i].pe << setw(3) << t[i].pp
             << setw(3) << t[i].gf << setw(3) << t[i].gc
             << setw(4) << dif(t[i]) << setw(4) << t[i].pts
             << "\n";
}

// Partidos de la fecha 2: se agregan al archivo del Tema 1
void registrarFecha2() {
    Partido nuevos[] = {
        {107, "Estrella Andina", 2, 0, "Juventud Puno"},
        {105, "Union Juliaca",   3, 1, "Dep. Titicaca"},
        {110, "Atletico Lampa",  1, 1, "Juventud Puno"},
        {106, "Real Chucuito",   0, 2, "Estrella Andina"},
        {109, "Dep. Titicaca",   2, 2, "Atletico Lampa"},
        {108, "Juventud Puno",   1, 0, "Real Chucuito"},
    };
    ofstream f(ARCH_BIN, ios::binary | ios::app);
    for (const Partido& p : nuevos)
        f.write(reinterpret_cast<const char*>(&p),
                sizeof(Partido));
}

// Carga en un arreglo los partidos guardados en el archivo
int cargarPartidos(Partido v[]) {
    ifstream f(ARCH_BIN, ios::binary);
    int n = 0;
    while (n < MAX && f.read(reinterpret_cast<char*>(&v[n]),
                             sizeof(Partido)))
        n++;
    return n;
}

// ==================== BUSQUEDA ====================

// LINEAL: busca un equipo por nombre, no necesita orden
int busquedaLineal(Equipo t[], int m, const char* nom,
                   int& comp) {
    comp = 0;
    for (int i = 0; i < m; i++) {
        comp++;
        if (strcmp(t[i].nombre, nom) == 0) return i;
    }
    return -1;
}

// BINARIA: busca un partido por codigo; DEBE estar ordenado
int busquedaBinaria(Partido v[], int n, int cod, int& comp) {
    int izq = 0, der = n - 1;
    comp = 0;
    while (izq <= der) {
        int medio = (izq + der) / 2;
        comp++;
        if (v[medio].codigo == cod) return medio;
        if (v[medio].codigo < cod) izq = medio + 1;
        else                       der = medio - 1;
    }
    return -1;
}

// Suma el resultado de un partido a la fila de un equipo
void sumar(Equipo& e, int gf, int gc) {
    e.pj++; e.gf += gf; e.gc += gc;
    if (gf > gc)       { e.pg++; e.pts += 3; }
    else if (gf == gc) { e.pe++; e.pts += 1; }
    else                 e.pp++;
}

// Arma la tabla de posiciones usando la busqueda lineal
int construirTabla(Partido v[], int n, Equipo t[]) {
    int m = 0, comp;
    for (int i = 0; i < n; i++) {
        const char* eq[2] = {v[i].local, v[i].visitante};
        for (int k = 0; k < 2; k++) {
            int pos = busquedaLineal(t, m, eq[k], comp);
            if (pos == -1) {                 // equipo nuevo
                t[m] = Equipo{};
                strcpy(t[m].nombre, eq[k]);
                pos = m++;
            }
            int gl = v[i].golesLocal, gv = v[i].golesVisita;
            if (k == 0) sumar(t[pos], gl, gv);   // como local
            else        sumar(t[pos], gv, gl);   // como visitante
        }
    }
    return m;
}

// ================== ORDENAMIENTO ==================

// BURBUJA: tabla de posiciones (puntos y luego diferencia)
void burbujaPorPuntos(Equipo t[], int m) {
    for (int i = 0; i < m - 1; i++) {
        bool huboCambio = false;
        for (int j = 0; j < m - 1 - i; j++) {
            bool menor = t[j].pts < t[j + 1].pts ||
                         (t[j].pts == t[j + 1].pts &&
                          dif(t[j]) < dif(t[j + 1]));
            if (menor) {
                swap(t[j], t[j + 1]);
                huboCambio = true;
            }
        }
        if (!huboCambio) break;        // ya esta ordenado
    }
}

// SELECCION: equipos por nombre (A-Z)
void seleccionPorNombre(Equipo t[], int m) {
    for (int i = 0; i < m - 1; i++) {
        int menor = i;
        for (int j = i + 1; j < m; j++)
            if (strcmp(t[j].nombre, t[menor].nombre) < 0)
                menor = j;
        if (menor != i) swap(t[i], t[menor]);
    }
}

// INSERCION: partidos por codigo (necesario para la binaria)
void insercionPorCodigo(Partido v[], int n) {
    for (int i = 1; i < n; i++) {
        Partido clave = v[i];
        int j = i - 1;
        while (j >= 0 && v[j].codigo > clave.codigo) {
            v[j + 1] = v[j];           // desplazar a la derecha
            j--;
        }
        v[j + 1] = clave;
    }
}

int main() {
    Partido partidos[MAX];
    Equipo  tabla[MAX];
    int n = cargarPartidos(partidos);
    if (n <= 4) {              // solo hay partidos del Tema 1
        registrarFecha2();
        n = cargarPartidos(partidos);
    }
    int m = construirTabla(partidos, n, tabla);
    int comp, p;

    cout << "=== " << n << " PARTIDOS LEIDOS ===\n";
    for (int i = 0; i < n; i++) mostrarPartido(partidos[i]);

    burbujaPorPuntos(tabla, m);
    cout << "\n=== TABLA DE POSICIONES (Burbuja) ===\n";
    mostrarTabla(tabla, m);

    seleccionPorNombre(tabla, m);
    cout << "\n=== EQUIPOS A-Z (Seleccion) ===\n";
    mostrarTabla(tabla, m);

    const char* eq = "Real Chucuito";
    p = busquedaLineal(tabla, m, eq, comp);
    cout << "\nLineal '" << eq << "': pos " << p << ", "
         << tabla[p].pts << " pts, " << comp << " comp.\n";

    insercionPorCodigo(partidos, n);
    cout << "\n=== PARTIDOS POR CODIGO (Insercion) ===\n";
    for (int i = 0; i < n; i++) mostrarPartido(partidos[i]);

    p = busquedaBinaria(partidos, n, 108, comp);
    cout << "\nBinaria partido 108: "
         << (p == -1 ? "no existe" : partidos[p].local)
         << ", " << comp << " comp.\n";

    p = busquedaBinaria(partidos, n, 115, comp);
    cout << "Binaria partido 115: "
         << (p == -1 ? "no existe" : partidos[p].local)
         << ", " << comp << " comp.\n";
    return 0;
}
