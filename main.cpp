//Proyecto de Bianca Rivera
#include <iostream>
#include <string>

using namespace std;

// Datos del estudiante [cite: 18, 19, 20]
struct Estudiante {
    string nombre;
    string codigo;
};

//Lista Doblemente Enlazada [cite: 35, 37, 68]
struct Nodo {
    Estudiante dato;
    Nodo* siguiente;
    Nodo* anterior;
};

// Gestionar la cola de atención [cite: 8, 23]
class GestionEstudiantes {
private:
    Nodo* inicio;
    Nodo* fin;

public:
    GestionEstudiantes() {
        inicio = NULL;
        fin = NULL;
    }

    // Registrar estudiante (Insertar al final) [cite: 12, 17, 21]
    void registrarEstudiante(string nom, string cod) {
        Nodo* nuevo = new Nodo();
        nuevo->dato.nombre = nom;
        nuevo->dato.codigo = cod;
        nuevo->siguiente = NULL;
        nuevo->anterior = fin;

        if (inicio == NULL) {
            inicio = nuevo;
            fin = nuevo;
        } else {
            fin->siguiente = nuevo;
            fin = nuevo;
        }
        cout << "Estudiante registrado con exito." << endl;
    }

    // Atender estudiante  [cite: 13, 22, 23, 24]
    void atenderEstudiante() {
        if (inicio == NULL) {
            cout << "No hay estudiantes en espera." << endl;
            return;
        }

        Nodo* aux = inicio;
        cout << "Atendiendo a: " << aux->dato.nombre << " (Cod: " << aux->dato.codigo << ")" << endl;

        inicio = inicio->siguiente;
        if (inicio != NULL) {
            inicio->anterior = NULL;
        } else {
            fin = NULL;
        }
        delete aux;
    }

    // Mostrar estudiantes en espera cite: 14, 25, 26]
    void mostrarEstudiantes() {
        if (inicio == NULL) {
            cout << "La lista esta vacia." << endl;
            return;
        }

        Nodo* actual = inicio;
        int pos = 1;
        cout << "--- Estudiantes en Espera ---" << endl;
        while (actual != NULL) {
            cout << pos << ". " << actual->dato.nombre << " [" << actual->dato.codigo << "]" << endl;
            actual = actual->siguiente;
            pos++;
        }
    }

    //Buscar estudiante por nombre [cite: 15, 27, 28, 29]
    void buscarEstudiante(string nom) {
        if (inicio == NULL) {
            cout << "La lista esta vacia." << endl;
            return;
        }

        Nodo* actual = inicio;
        int pos = 1;
        bool encontrado = false;

        while (actual != NULL) {
            if (actual->dato.nombre == nom) {
                cout << "Estudiante encontrado: " << actual->dato.nombre;
                cout << " en la posicion: " << pos << endl;
                encontrado = true;
                break;
            }
            actual = actual->siguiente;
            pos++;
        }

        if (!encontrado) {
            cout << "Estudiante no encontrado." << endl;
        }
    }
};

int main() {
    GestionEstudiantes lista;
    int opcion;
    string nombre, codigo;

    do {
        // Menu
        cout << "\n--- MENU DE GESTION ---" << endl;
        cout << "1. Registrar estudiante" << endl;
        cout << "2. Atender estudiante" << endl;
        cout << "3. Mostrar estudiantes en espera" << endl;
        cout << "4. Buscar estudiante por nombre" << endl;
        cout << "5. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion) {
            case 1:
                cout << "Nombre: "; getline(cin, nombre);
                cout << "Codigo: "; getline(cin, codigo);
                lista.registrarEstudiante(nombre, codigo);
                break;
            case 2:
                lista.atenderEstudiante();
                break;
            case 3:
                lista.mostrarEstudiantes();
                break;
            case 4:
                cout << "Ingrese nombre a buscar: "; getline(cin, nombre);
                lista.buscarEstudiante(nombre);
                break;
            case 5:
                cout << "Saliendo del sistema..." << endl;
                break;
            default:
                cout << "Opcion no valida." << endl;
        }
    } while (opcion != 5);

    return 0;
    //fin
}
