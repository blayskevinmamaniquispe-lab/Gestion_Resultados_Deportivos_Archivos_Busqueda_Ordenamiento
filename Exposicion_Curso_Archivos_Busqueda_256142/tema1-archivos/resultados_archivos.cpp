// =============================================================
//  TEMA 1: ARCHIVOS EN C++
//  Aplicacion: Gestion de resultados deportivos
//  Mamani Quispe Blays Kevin - Codigo 256142
// =============================================================
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

struct Partido {
    int  codigo;            // numero de partido
    char local[20];         // equipo local
    int  golesLocal;
    int  golesVisita;
    char visitante[20];     // equipo visitante
};

const char* ARCH_BIN = "partidos.dat";     // datos (binario)
const char* ARCH_TXT = "resultados.txt";   // reporte (texto)

// Devuelve el ganador del partido o "Empate"
const char* ganador(const Partido& p) {
    if (p.golesLocal > p.golesVisita) return p.local;
    if (p.golesVisita > p.golesLocal) return p.visitante;
    return "Empate";
}

// Muestra un partido en una linea de la consola
void mostrarPartido(const Partido& p) {
    cout << left << setw(5) << p.codigo << setw(19) << p.local
         << p.golesLocal << " - " << p.golesVisita << "  "
         << p.visitante << "\n";
}

// 1) ESCRIBIR: agrega un partido al final del archivo
void registrarPartido(const Partido& p) {
    ofstream f(ARCH_BIN, ios::binary | ios::app);
    if (!f) { cout << "Error al abrir\n"; return; }
    f.write(reinterpret_cast<const char*>(&p),
            sizeof(Partido));
    f.close();
}

// 2) LEER: recorre el archivo de inicio a fin
void listarPartidos() {
    ifstream f(ARCH_BIN, ios::binary);
    if (!f) { cout << "Sin partidos\n"; return; }
    Partido p;
    while (f.read(reinterpret_cast<char*>(&p),
                  sizeof(Partido)))
        mostrarPartido(p);
    f.close();
}

// 3) BUSCAR: lectura secuencial hasta hallar el codigo
bool buscarPartido(int codigo, Partido& encontrado) {
    ifstream f(ARCH_BIN, ios::binary);
    Partido p;
    while (f.read(reinterpret_cast<char*>(&p),
                  sizeof(Partido))) {
        if (p.codigo == codigo) {
            encontrado = p;
            return true;
        }
    }
    return false;
}

// 4) CORREGIR: acceso directo al registro con seekp
bool corregirResultado(int codigo, int gl, int gv) {
    fstream f(ARCH_BIN, ios::binary | ios::in | ios::out);
    Partido p;
    int pos = 0;                       // n.o de registro
    while (f.read(reinterpret_cast<char*>(&p),
                  sizeof(Partido))) {
        if (p.codigo == codigo) {
            p.golesLocal = gl;
            p.golesVisita = gv;
            f.seekp(pos * sizeof(Partido));  // saltar
            f.write(reinterpret_cast<char*>(&p),
                    sizeof(Partido));
            return true;
        }
        pos++;
    }
    return false;
}

// 5) EXPORTAR: genera el reporte en un archivo de texto
void exportarResultados() {
    ifstream in(ARCH_BIN, ios::binary);
    ofstream out(ARCH_TXT);                    // modo texto
    Partido p;
    int total = 0, goles = 0;
    out << "RESULTADOS - TORNEO DEPORTIVO PUNO\n";
    while (in.read(reinterpret_cast<char*>(&p),
                   sizeof(Partido))) {
        out << p.codigo << ";" << p.local << ";" << p.golesLocal
            << "-" << p.golesVisita << ";" << p.visitante
            << ";" << ganador(p) << "\n";
        total++;
        goles += p.golesLocal + p.golesVisita;
    }
    out << "PARTIDOS: " << total << "  GOLES: " << goles
        << "\n";
    cout << "Reporte generado en " << ARCH_TXT << "\n";
}

int main() {
    remove(ARCH_BIN);          // demo desde cero

    Partido fecha1[] = {
        {101, "Juventud Puno",   2, 1, "Union Juliaca"},
        {102, "Real Chucuito",   0, 0, "Atletico Lampa"},
        {103, "Dep. Titicaca",   1, 3, "Estrella Andina"},
        {104, "Union Juliaca",   2, 2, "Real Chucuito"},
    };
    for (const Partido& p : fecha1) registrarPartido(p);

    cout << "=== PARTIDOS REGISTRADOS ===\n";
    listarPartidos();

    Partido b;
    cout << "\nBuscar partido 103 -> ";
    if (buscarPartido(103, b)) mostrarPartido(b);
    else cout << "no existe\n";

    cout << "\nCorregir partido 102 (0-0 -> 1-0)\n";
    corregirResultado(102, 1, 0);
    listarPartidos();

    cout << "\n";
    exportarResultados();
    cout << sizeof(Partido) << " bytes por partido\n";
    return 0;
}
