// Control de computadoras del laboratorio de informatica
//
// Problema: el laboratorio llevaba el control en un cuaderno y,
// como nadie validaba el estado, se asignaban equipos que ya estaban en uso o
// que estaban danados. 

// Objetivo: Que cada Computadora conozca su propio estado y se
// niegue a hacer operaciones que no tienen sentido como asignar un equipo ya ocupado.

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
using namespace std;


class Computadora {
    // Los 5 atributos que pide la actividad, encapsualdos dentro de la clase, requisito 1
private:
        //Identificador del equipo
    string codigo;
    string marca;
    int memoriaRAM;   
    bool disponible;  
    bool dañada;      

public:
    // Recibe codigo, marca y ram. Ram comienza en 1 para validacion, de ser menor a 1gb retorna error.
    // Requisito 2
    Computadora(const string& c, const string& m, int ram)
        : codigo(c), marca(m), memoriaRAM(1), disponible(true), dañada(false) {
        setMemoriaRAM(ram); 
    }

    //GET: Devuelven el valor de cada atributo con el const sin modificar el objeto
    string getCodigo() const { return codigo; }
    string getMarca() const { return marca; }
    int getMemoriaRAM() const { return memoriaRAM; }
    bool getDisponible() const { return disponible; }
    bool getDañada() const { return dañada; }

    //SET: setCodigo y setMarca rechazan los textos vacios y setMemoriaRAM es la validacion del requisito 3
    bool setCodigo(const string& c) {
        if (c.empty()) {
            cout << "Error: el codigo no puede estar vacio.\n";
            return false;
        }
        codigo = c;
        return true;
    }

    bool setMarca(const string& m) {
        if (m.empty()) {
            cout << "Error: la marca no puede estar vacia.\n";
            return false;
        }
        marca = m;
        return true;
    }

    bool setMemoriaRAM(int ram) {
        if (ram <= 0) {
            cout << "Error: la memoria RAM debe ser mayor que cero.\n";
            return false;
        }
        memoriaRAM = ram;
        return true;
    }

    void setDisponible(bool d) { disponible = d; }
    void setDañada(bool d) { dañada = d; }


    // Requisito 4, Revision del daño del equipo antes de la asignacion de este
    bool asignar() {
        if (dañada) {
            cout << "No se puede asignar: el equipo " << codigo << " esta dañado.\n";
            return false;
        }
        if (!disponible) {
            cout << "No se puede asignar: el equipo " << codigo << " ya esta ocupado.\n";
            return false;
        }
        disponible = false;
        cout << "Equipo " << codigo << " asignado correctamente.\n";
        return true;
    }

    // OSe utiliza cuando el estudiante termina la practica y devuelve el equipo, requisito 5
    bool liberar() {
        if (disponible) {
            cout << "No se puede liberar: el equipo " << codigo << " no esta ocupado.\n";
            return false;
        }
        disponible = true;
        cout << "Equipo " << codigo << " liberado correctamente.\n";
        return true;
    }

    bool reportarDano() {
        if (dañada) {
            cout << "El equipo " << codigo << " ya estaba reportado como dañado.\n";
            return false;
        }
        dañada = true;
        if (!disponible) {
            disponible = true; // un equipo dañado deja de estar en uso
            cout << "Dano reportado. El equipo " << codigo << " estaba ocupado y fue liberado.\n";
        } else {
            cout << "Dano reportado en el equipo " << codigo << ".\n";
        }
        return true;
    }

    bool reparar() {
        if (!dañada) {
            cout << "No se puede reparar: el equipo " << codigo << " no esta dañado.\n";
            return false;
        }
        dañada = false;
        cout << "Equipo " << codigo << " reparado correctamente.\n";
        return true;
    }

    void mostrarInformacion() const {
        string estado;
        if (dañada) {
            estado = "Dañado";
        } else if (disponible) {
            estado = "Disponible";
        } else {
            estado = "Ocupado";
        }
        cout << "Codigo: " << codigo
             << " | Marca: " << marca
             << " | RAM: " << memoriaRAM << " GB"
             << " | Estado: " << estado << "\n";
    }
};

//Funciones de Entrada
string leerTexto(const string& mensaje) {
    string linea;
    while (true) {
        cout << mensaje;
        if (!getline(cin, linea)) {
            cout << "\nEntrada finalizada. Saliendo del programa.\n";
            exit(0);
        }

        size_t ini = linea.find_first_not_of(" \t");
        size_t fin = linea.find_last_not_of(" \t");
        if (ini != string::npos) {
            return linea.substr(ini, fin - ini + 1);
        }
        cout << "Error: no puede estar vacio.\n";
    }
}

int leerEntero(const string& mensaje) {
    string linea;
    while (true) {
        cout << mensaje;
        if (!getline(cin, linea)) {
            cout << "\nEntrada finalizada. Saliendo del programa.\n";
            exit(0);
        }
        try {
            size_t pos = 0;
            int valor = stoi(linea, &pos);
            bool resto_valido = true;
            for (size_t i = pos; i < linea.size(); i++) {
                if (linea[i] != ' ' && linea[i] != '\t') {
                    resto_valido = false;
                }
            }
            if (resto_valido) {
                return valor;
            }
        } catch (...) {
          
        }
        cout << "Error: ingrese un numero valido.\n";
    }
}


//vector como lista dinamica para guardar elementos del mismo tipo, agregados con push_back, requisito 6
bool existeCodigo(const vector<Computadora>& lista, const string& codigo) {
    for (size_t i = 0; i < lista.size(); i++) {
        if (lista[i].getCodigo() == codigo) {
            return true;
        }
    }
    return false;
}

void registrarEquipo(vector<Computadora>& lista) {
    string codigo;
    while (true) {
        codigo = leerTexto("  Codigo: ");
        if (existeCodigo(lista, codigo)) {
            cout << "Error: Codigo de equipo ya existente.\n";
        } else {
            break;
        }
    }
    string marca = leerTexto("  Marca: ");
    int ram = leerEntero("  Memoria RAM (GB): ");
    while (ram <= 0) {
        cout << "Error: la memoria RAM debe ser mayor que cero.\n";
        ram = leerEntero("  Memoria RAM (GB): ");
    }
    lista.push_back(Computadora(codigo, marca, ram));
    cout << "Equipo registrado correctamente.\n";
}

void mostrarTodos(const vector<Computadora>& lista) {
    cout << "\n--- LISTA DE EQUIPOS ---\n";
    if (lista.empty()) {
        cout << "No hay equipos registrados.\n";
        return;
    }
    for (size_t i = 0; i < lista.size(); i++) {
        cout << (i + 1) << ". ";
        lista[i].mostrarInformacion();
    }
}


//Menu para interaccion con el usuario y gestion de equipos, requisito 7
void mostrarMenu(int seleccionado, const vector<Computadora>& lista) {
    cout << "\n~~~~ LABORATORIO DE INFORMATICA - LOS SABIOS ~~~~\n";
    if (seleccionado >= 0) {
        cout << "Equipo elegido: " << lista[seleccionado].getCodigo() << "\n";
    } else {
        cout << "Equipo elegido: (ninguno)\n";
    }
    cout << "#1. Elegir un equipo\n"
         << "#2. Asignar equipo\n"
         << "#3. Liberar equipo\n"
         << "#4. Reportar dano\n"
         << "#5. Reparar equipo\n"
         << "#6. Mostrar informacion del equipo elegido\n"
         << "#7. Mostrar todos los equipos\n"
         << "#8. Registrar un equipo nuevo\n"
         << "#0. Salir\n";
}

int main() {
    vector<Computadora> equipos;

    cout << "ººº REGISTRO INICIAL DE EQUIPOS (minimo 3) ººº\n";
    for (int i = 1; i <= 3; i++) {
        cout << "Equipo " << i << ":\n";
        registrarEquipo(equipos);
    }

    int seleccionado = -1;
    int opcion;

    do {
        mostrarMenu(seleccionado, equipos);
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
            case 1: {
                mostrarTodos(equipos);
                int n = leerEntero("Numero del equipo a elegir: ");
                if (n >= 1 && n <= (int)equipos.size()) {
                    seleccionado = n - 1;
                    cout << "Equipo " << equipos[seleccionado].getCodigo() << " seleccionado.\n";
                } else {
                    cout << "Error: Numero invalido de equipo.\n";
                }
                break;
            }
            
// Mensajes de respuesta cuando una operacion no pueda realizarse o retorne null, requisito 8
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                if (seleccionado < 0) {
                    cout << "Por favor, elija un equipo (opcion 1).\n";
                } else if (opcion == 2) {
                    equipos[seleccionado].asignar();
                } else if (opcion == 3) {
                    equipos[seleccionado].liberar();
                } else if (opcion == 4) {
                    equipos[seleccionado].reportarDano();
                } else if (opcion == 5) {
                    equipos[seleccionado].reparar();
                } else {
                    equipos[seleccionado].mostrarInformacion();
                }
                break;
            case 7:
                mostrarTodos(equipos);
                break;
            case 8:
                cout << "Añadir nuevo equipo:\n";
                registrarEquipo(equipos);
                break;
            case 0:
                cout << "Saliendo del programa.\n";
                break;
            default:
                cout << "Opcion no valida. Intente de nuevo.\n";
        }
    } while (opcion != 0);

    return 0;
}