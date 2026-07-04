#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX = 90;
const string archivo = "invitados.txt";

struct Invitado {
    int ticket;
    string nombre;
    string apellido;
    int dni;
    string celular;
    bool asistencia;
};

Invitado lista[MAX];
int contador = 0;


void guardar();
void cargar();
void agregar();
void eliminar();
void modificar();
void listar();
void buscar();
void confirmar();

int main() {
    cargar();

    int op;
    do {
        cout << "==============================================\n";
        cout << "   THE STUDIO 54 - ACCESS PASS - MENU PRINCIPAL\n";
        cout << "==============================================\n";
        cout << "1. Cargar invitado (Alta)\n";
        cout << "2. Eliminar invitado (Baja)\n";
        cout << "3. Modificar invitado\n";
        cout << "4. Listar invitados\n";
        cout << "5. Buscar invitado por numero de ticket\n";
        cout << "6. Confirmar / Cancelar asistencia\n";
        cout << "7. Salir\n";
        cout << "==============================================\n";
        cin >> op;

        switch (op) {
            case 1: agregar(); break;
            case 2: eliminar(); break;
            case 3: modificar(); break;
            case 4: listar(); break;
            case 5: buscar(); break;
            case 6: confirmar(); break;
        }

    } while (op != 7);

    return 0;
}


void guardar() {
    ofstream f(archivo);
    for (int i = 0; i < contador; i++) {
        f << lista[i].ticket << ","
          << lista[i].nombre << ","
          << lista[i].apellido << ","
          << lista[i].dni << ","
          << lista[i].celular << ","
          << lista[i].asistencia << endl;
    }
    f.close();
}

void cargar() {
    ifstream f(archivo);
    while (f >> lista[contador].ticket) {
        f.ignore();
        getline(f, lista[contador].nombre, ',');
        getline(f, lista[contador].apellido, ',');
        f >> lista[contador].dni;
        f.ignore();
        getline(f, lista[contador].celular, ',');
        f >> lista[contador].asistencia;
        contador++;
    }
    f.close();
}

void agregar() {
    if (contador >= MAX) {
        cout << "Lista llena\n";
        return;
    }

    int t;
    bool repetido;

    do {
        cout << "Ticket: ";
        cin >> t;

        repetido = false;
        for (int i = 0; i < contador; i++) {
            if (lista[i].ticket == t) {
                repetido = true;
            }
        }

        if (repetido) {
            cout << "Ya existe\n";
        }

    } while (repetido);

    lista[contador].ticket = t;
    cin.ignore();

    cout << "Nombre: ";
    getline(cin, lista[contador].nombre);

    cout << "Apellido: ";
    getline(cin, lista[contador].apellido);

    cout << "DNI: ";
    cin >> lista[contador].dni;
    cin.ignore();

    cout << "Celular: ";
    getline(cin, lista[contador].celular);

    lista[contador].asistencia = false;

    contador++;
    guardar();
}

void eliminar() {
    int t;
    cout << "Ticket a eliminar: ";
    cin >> t;

    for (int i = 0; i < contador; i++) {
        if (lista[i].ticket == t) {
            for (int j = i; j < contador - 1; j++) {
                lista[j] = lista[j + 1];
            }
            contador--;
            guardar();
            cout << "Eliminado\n";
            return;
        }
    }

    cout << "No encontrado\n";
}

void modificar() {
    int t;
    cout << "Ticket: ";
    cin >> t;
    cin.ignore();

    for (int i = 0; i < contador; i++) {
        if (lista[i].ticket == t) {
            cout << "Nuevo nombre: ";
            getline(cin, lista[i].nombre);

            cout << "Nuevo apellido: ";
            getline(cin, lista[i].apellido);

            cout << "Nuevo celular: ";
            getline(cin, lista[i].celular);

            cout << "Asistencia SI (1) - NO (0): ";
            cin >> lista[i].asistencia;

            guardar();
            return;
        }
    }

    cout << "No encontrado\n";
}

void listar() {
    int op;
    cout << "1 Todos\n2 Confirmados\n3 No confirmados\n";
    cin >> op;

    for (int i = 0; i < contador; i++) {
        if (op == 1 ||
           (op == 2 && lista[i].asistencia) ||
           (op == 3 && !lista[i].asistencia)) {

            cout << lista[i].ticket << " "
                 << lista[i].nombre << " "
                 << lista[i].apellido << " "
                 << lista[i].dni << " "
                 << lista[i].celular << " "
                 << (lista[i].asistencia ? "Si" : "No") << endl;
        }
    }
}

void buscar() {
    int t;
    cout << "Ticket: ";
    cin >> t;

    for (int i = 0; i < contador; i++) {
        if (lista[i].ticket == t) {
            cout << lista[i].nombre << " "
                 << lista[i].apellido << endl;
            return;
        }
    }

    cout << "No encontrado\n";
}

void confirmar() {
    int t;
    cout << "Ticket: ";
    cin >> t;

    for (int i = 0; i < contador; i++) {
        if (lista[i].ticket == t) {
            cout << "1 confirmar / 0 cancelar: ";
            cin >> lista[i].asistencia;
            guardar();
            return;
        }
    }

    cout << "No encontrado\n";
}