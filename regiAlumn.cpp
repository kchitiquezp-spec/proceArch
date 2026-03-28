#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>
#include <iomanip>
using namespace std;
//INCLUDES 

const char* ARCHIVO_TXT  = "alumnos.txt";
const char* ARCHIVO_BIN  = "alumnos.dat";
const char* ARCHIVO_TEMP = "temp.txt";

// ESTRUCTURA PARA EL ARCHIVO BIN
struct Alumno {
    int    id;
    char   nombre[40];
    float  nota;
};


//  ARCHIVO.TXT
//AGREGAR A UN ALUMNO AL ARCHIVO DE TEXTO
void crearAlumnoTxt(int id, const char* nombre, float nota) {
    ofstream arch(ARCHIVO_TXT, ios::app);   //APERTURA
    if (!arch) {
        cerr << "ERROR: no se pudo abrir " << ARCHIVO_TXT << "\n";
        return;
    }
    arch << id << "," << nombre << "," << fixed << setprecision(2) << nota << "\n";
    arch.close();
    cout << "alumno guardado en " << ARCHIVO_TXT << "\n";
}

//LISTAR TODOS LOS ARCHIVOS TXT
void listarAlumnosTxt() {
    ifstream arch(ARCHIVO_TXT);
    if (!arch) {
        cerr << "ERROR No se pudo abrir " << ARCHIVO_TXT << "\n";
        return;
    }

    cout << "\n--- Listado de alumnos (texto) ---\n";
    cout << "ID\tNombre\t\t\tNota\n";
    cout << string(34, '-') << "\n";

    string linea;
    while (getline(arch, linea)) {
        //ID, NOMBRE, NOTA
        int pos1 = linea.find(',');
        int pos2 = linea.rfind(',');
        int id    = stoi(linea.substr(0, pos1));
        string nombre = linea.substr(pos1 + 1, pos2 - pos1 - 1);
        float  nota  = stof(linea.substr(pos2 + 1));

        cout << id << "\t" << nombre << "\t\t" << fixed << setprecision(2) << nota << "\n";
    }
    arch.close();
}

//BUSCAR ALUMNO POR ID
bool buscarAlumnoTxt(int idBuscar) {
    ifstream arch(ARCHIVO_TXT);
    if (!arch) {
        cerr << "ERROR: no se pudo abrir " << ARCHIVO_TXT << "\n";
        return false;
    }

    string linea;
    while (getline(arch, linea)) {
        int pos1 = linea.find(',');
        int id    = stoi(linea.substr(0, pos1));
        if (id == idBuscar) {

            int    pos2  = linea.rfind(',');
            string nombre = linea.substr(pos1 + 1, pos2 - pos1 - 1);
            float  nota   = stof(linea.substr(pos2 + 1));

            cout << "\nalumno encontrado:\n";
            cout << "  ID: " << id << "\n";
            cout << "  Nombre: " << nombre << "\n";
            cout << "  Nota: " << fixed << setprecision(2) << nota << "\n";
            arch.close();
            return true;
        }
    }
    arch.close();
    cout << "no se encontro el alumno con ID " << idBuscar << "\n";
    return false;
}

//ACTUALIZAR NOTA DEL ALUMNO POR UNA TEMPORAL
bool actualizarNotaTxt(int idActualizar, float nuevaNota) {
    ifstream archOrig(ARCHIVO_TXT);
    if (!archOrig) {
        cerr << "ERROR: no se pudo abrir " << ARCHIVO_TXT << "\n";
        return false;
    }

    ofstream archTemp(ARCHIVO_TEMP);
    if (!archTemp) {
        cerr << "ERROR: no se pudo crear el archivo temporal\n";
        archOrig.close();
        return false;
    }

    bool encontrado = false;
    string linea;

    while (getline(archOrig, linea)) {
        int pos1 = linea.find(',');
        int id    = stoi(linea.substr(0, pos1));

        if (id == idActualizar) {
            int    pos2  = linea.rfind(',');
            string nombre = linea.substr(pos1 + 1, pos2 - pos1 - 1);
            //ESCRIBIR NOTA ACTUALIZADA 
            archTemp << id << "," << nombre << ","
                     << fixed << setprecision(2) << nuevaNota << "\n";
            encontrado = true;
        } else {
            archTemp << linea << "\n";
        }
    }

    archOrig.close();
    archTemp.close();

    if (encontrado) {
        remove(ARCHIVO_TXT);               // ELIMINAR  EL ARCHIVO ORIGINAL
        rename(ARCHIVO_TEMP, ARCHIVO_TXT); // RENOMBRAR TEMPORAL AL ORIGNIAL
        cout << "nota actualizada del alumno " << idActualizar << " -> "
             << fixed << setprecision(2) << nuevaNota << "\n";
    } else {
        remove(ARCHIVO_TEMP);
        cout << "no se encontro el alumno con ID " << idActualizar << "\n";
    }
    return encontrado;
}


//  ACCESO ALEATORIO

//ESCRIBIR UN REGISTRO EN EL BIN
void crearAlumnoBin(const Alumno& a) {
    //AGREGAR SIN BORRAR LOS ANTERIORES
    ofstream arch(ARCHIVO_BIN, ios::binary | ios::app);
    if (!arch) {
        cerr << "ERROR: no se pudo abrir " << ARCHIVO_BIN << "\n";
        return;
    }
    arch.write(reinterpret_cast<const char*>(&a), sizeof(Alumno));
    arch.close();
    cout << "alumno  guardado, ID=" << a.id << "\n";
}

//LEER UN REGISTRO POR ARCHIVO
bool leerAlumnoBinPorIndice(int indice) {
    ifstream arch(ARCHIVO_BIN, ios::binary);
    if (!arch) {
        cerr << "ERROR: no se pudo abrir " << ARCHIVO_BIN << "\n";
        return false;
    }

    //MOVER EL UNTERO AL REGISTRO
    streampos posicion = static_cast<streampos>(indice) * sizeof(Alumno);
    arch.seekg(posicion);

    Alumno a;
    arch.read(reinterpret_cast<char*>(&a), sizeof(Alumno));

    if (!arch) {
        cout << "no existe registro en el indice " << indice << "\n";
        arch.close();
        return false;
    }

    cout << "\nregistro en indice " << indice << ":\n";
    cout << "  ID: " << a.id << "\n";
    cout << "  Nombre: " << a.nombre << "\n";
    cout << "  Nota: " << a.nota << "\n";

    arch.close();
    return true;
}

//RECORRIENDO LOS ARCHIVOS Y MOSTRANDO SU CONTENIDO
void listarAlumnosBin() {
    ifstream arch(ARCHIVO_BIN, ios::binary);
    if (!arch) {
        cerr << "ERROR: no se pudo abrir " << ARCHIVO_BIN << "\n";
        return;
    }

    cout << "\n--- Listado de alumnos ---\n";
    cout << "ID\tNombre\t\t\tNota\n";
    cout << string(34, '-') << "\n";

    Alumno a;
    while (arch.read(reinterpret_cast<char*>(&a), sizeof(Alumno))) {
        cout << a.id << "\t" << a.nombre << "\t\t" << a.nota << "\n";
    }
    arch.close();
}



int main() {
    cout << "-------------------------------------------\n";
    cout << "  Sistema de Alumnos - Archivos en C++\n";
    cout << "-------------------------------------------\n\n";

    cout << ">>> PARTE 1: Archivo de texto (" << ARCHIVO_TXT << ")\n\n";

    crearAlumnoTxt(1, "Ana Lopez",    9.5f);
    crearAlumnoTxt(2, "Luis Torres",  7.0f);
    crearAlumnoTxt(3, "Maria Reyes",  8.3f);
    crearAlumnoTxt(4, "Carlos Diaz",  6.1f);

    listarAlumnosTxt();

    cout << "\n--- Buscar ID=2 ---\n";
    buscarAlumnoTxt(2);

    cout << "\n--- Actualizar nota de ID=3 a 9.8 ---\n";
    actualizarNotaTxt(3, 9.8f);

    cout << "\n--- Listado tras la actualización ---\n";
    listarAlumnosTxt();

//BIN
    Alumno alumnos[] = {
        {1, "Ana Lopez",    9.5f},
        {2, "Luis Torres",  7.0f},
        {3, "Maria Reyes",  9.8f},
        {4, "Carlos Diaz",  6.1f}
    };

    for (const Alumno& a : alumnos)
        crearAlumnoBin(a);
    leerAlumnoBinPorIndice(2);

    cout << "\nRecorrido completo\n";
    listarAlumnosBin();


    return 0;
}