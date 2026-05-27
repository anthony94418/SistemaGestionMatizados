#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
#include <cstdlib>
using namespace std;

struct NodoProducto {
    int    id;
    string nombre;
    string tipo;
    int    cantidad;
    float  precio;
    string estado;
    string fecha_ingreso;
    NodoProducto* siguiente;
};

struct NodoAccion {
    string tipo_accion;
    int    id;
    string dato1;
    string dato2;
    NodoAccion* siguiente;
};

struct NodoProveedor {
    string nombre;
    string tipo_mercancia;
    NodoProveedor* siguiente;
};

NodoProducto*  cabeza  = NULL;
NodoAccion*    tope    = NULL;
NodoProveedor* frente  = NULL;
NodoProveedor* final_c = NULL;

string intAString(int n) {
    char buf[30];
    sprintf(buf, "%d", n);
    return string(buf);
}

void apilarAccion(string tipo, int id, string dato1, string dato2) {
    NodoAccion* nuevo  = new NodoAccion();
    nuevo->tipo_accion = tipo;
    nuevo->id          = id;
    nuevo->dato1       = dato1;
    nuevo->dato2       = dato2;
    nuevo->siguiente   = tope;
    tope = nuevo;
}

void insertarProducto() {
    int   id, cantidad;
    float precio;
    string nombre, tipo, fecha;

    cout << "\n-- INSERTAR PRODUCTO --\n";
    cout << "ID del producto   : "; cin >> id;
    cin.ignore();
    cout << "Nombre            : "; getline(cin, nombre);
    cout << "Tipo (Pintura/Insumo/Herramienta): "; getline(cin, tipo);
    cout << "Cantidad          : "; cin >> cantidad;
    cout << "Precio (S/.)      : "; cin >> precio;
    cin.ignore();
    cout << "Fecha de ingreso  : "; getline(cin, fecha);

    if (cantidad < 0 || precio < 0) {
        cout << "Error: cantidad y precio no pueden ser negativos.\n";
        return;
    }

    NodoProducto* nuevo  = new NodoProducto();
    nuevo->id            = id;
    nuevo->nombre        = nombre;
    nuevo->tipo          = tipo;
    nuevo->cantidad      = cantidad;
    nuevo->precio        = precio;
    nuevo->estado        = "En stock";
    nuevo->fecha_ingreso = fecha;
    nuevo->siguiente     = NULL;

    if (cabeza == NULL) {
        cabeza = nuevo;
    } else {
        NodoProducto* actual = cabeza;
        while (actual->siguiente != NULL) {
            actual = actual->siguiente;
        }
        actual->siguiente = nuevo;
    }

    apilarAccion("INSERTAR", id, nombre, intAString(cantidad));
    cout << "Producto '" << nombre << "' registrado correctamente.\n";
}

void buscarProducto() {
    cout << "\n-- BUSCAR PRODUCTO --\n";
    cout << "1. Buscar por ID\n2. Buscar por nombre\nOpcion: ";
    int op; cin >> op; cin.ignore();

    NodoProducto* actual = cabeza;
    bool encontrado = false;

    if (op == 1) {
        int id; cout << "ID a buscar: "; cin >> id;
        while (actual != NULL) {
            if (actual->id == id) { encontrado = true; break; }
            actual = actual->siguiente;
        }
    } else {
        string nombre; cout << "Nombre a buscar: "; getline(cin, nombre);
        while (actual != NULL) {
            if (actual->nombre == nombre) { encontrado = true; break; }
            actual = actual->siguiente;
        }
    }

    if (encontrado) {
        cout << "\n--- Producto encontrado ---\n";
        cout << "ID       : " << actual->id           << "\n";
        cout << "Nombre   : " << actual->nombre        << "\n";
        cout << "Tipo     : " << actual->tipo          << "\n";
        cout << "Cantidad : " << actual->cantidad      << "\n";
        cout << "Precio   : S/. " << actual->precio   << "\n";
        cout << "Estado   : " << actual->estado        << "\n";
        cout << "Ingreso  : " << actual->fecha_ingreso << "\n";
    } else {
        cout << "Producto no encontrado.\n";
    }
}

void modificarEstado() {
    cout << "\n-- MODIFICAR ESTADO --\n";
    int id; cout << "ID del producto: "; cin >> id;

    NodoProducto* actual = cabeza;
    while (actual != NULL) {
        if (actual->id == id) {
            string estado_anterior = actual->estado;
            cout << "Estado actual: " << estado_anterior << "\n";
            cout << "Nuevo estado (En stock / Agotado / Danado): ";
            cin.ignore(); getline(cin, actual->estado);
            apilarAccion("MODIFICAR", id, estado_anterior, actual->estado);
            cout << "Estado actualizado correctamente.\n";
            return;
        }
        actual = actual->siguiente;
    }
    cout << "Producto no encontrado.\n";
}

void eliminarProducto() {
    cout << "\n-- ELIMINAR PRODUCTO --\n";
    int id; cout << "ID del producto a eliminar: "; cin >> id;

    if (cabeza == NULL) {
        cout << "El inventario esta vacio.\n";
        return;
    }

    NodoProducto* actual   = cabeza;
    NodoProducto* anterior = NULL;

    while (actual != NULL) {
        if (actual->id == id) {
            if (anterior == NULL) cabeza = actual->siguiente;
            else anterior->siguiente = actual->siguiente;
            cout << "Producto '" << actual->nombre << "' eliminado.\n";
            delete actual;
            return;
        }
        anterior = actual;
        actual   = actual->siguiente;
    }
    cout << "Producto no encontrado.\n";
}

void mostrarInventario() {
    cout << "\n========== INVENTARIO ==========\n";
    if (cabeza == NULL) {
        cout << "El inventario esta vacio.\n";
        return;
    }
    NodoProducto* actual = cabeza;
    int i = 1;
    while (actual != NULL) {
        cout << i++ << ". [ID:" << actual->id << "] "
             << actual->nombre  << " | " << actual->tipo
             << " | Cant: "     << actual->cantidad
             << " | S/."        << actual->precio
             << " | "           << actual->estado << "\n";
        actual = actual->siguiente;
    }
}

void deshacerUltimo() {
    if (tope == NULL) {
        cout << "No hay acciones para deshacer.\n";
        return;
    }

    NodoAccion* accion = tope;
    tope = tope->siguiente;

    if (accion->tipo_accion == "INSERTAR") {
        NodoProducto* actual   = cabeza;
        NodoProducto* anterior = NULL;
        while (actual != NULL) {
            if (actual->id == accion->id) {
                if (anterior == NULL) cabeza = actual->siguiente;
                else anterior->siguiente = actual->siguiente;
                cout << "Insercion de '" << accion->dato1 << "' revertida.\n";
                delete actual;
                break;
            }
            anterior = actual;
            actual   = actual->siguiente;
        }
    } else if (accion->tipo_accion == "MODIFICAR") {
        NodoProducto* actual = cabeza;
        while (actual != NULL) {
            if (actual->id == accion->id) {
                actual->estado = accion->dato1;
                cout << "Estado de ID " << accion->id
                     << " restaurado a: " << accion->dato1 << "\n";
                break;
            }
            actual = actual->siguiente;
        }
    }
    delete accion;
}

void mostrarPila() {
    cout << "\n=== PILA DE ACCIONES (tope -> base) ===\n";
    if (tope == NULL) {
        cout << "No hay acciones registradas.\n";
        return;
    }
    NodoAccion* actual = tope;
    int i = 1;
    while (actual != NULL) {
        cout << i++ << ". [" << actual->tipo_accion << "] ID:"
             << actual->id << " | " << actual->dato1 << "\n";
        actual = actual->siguiente;
    }
}


void encolarProveedor() {
    cout << "\n-- REGISTRAR PROVEEDOR --\n";
    string nombre, tipo;
    cin.ignore();
    cout << "Nombre del proveedor  : "; getline(cin, nombre);
    cout << "Tipo de mercancia     : "; getline(cin, tipo);

    NodoProveedor* nuevo  = new NodoProveedor();
    nuevo->nombre         = nombre;
    nuevo->tipo_mercancia = tipo;
    nuevo->siguiente      = NULL;

    if (frente == NULL) {
        frente  = nuevo;
        final_c = nuevo;
    } else {
        final_c->siguiente = nuevo;
        final_c = nuevo;
    }
    cout << "Proveedor '" << nombre << "' encolado correctamente.\n";
}

void atenderProveedor() {
    if (frente == NULL) {
        cout << "No hay proveedores en espera.\n";
        return;
    }
    NodoProveedor* atendido = frente;
    frente = frente->siguiente;
    if (frente == NULL) final_c = NULL;

    cout << "Atendiendo a: " << atendido->nombre
         << " | Mercancia: " << atendido->tipo_mercancia << "\n";
    delete atendido;
}

void mostrarCola() {
    cout << "\n=== COLA DE PROVEEDORES ===\n";
    if (frente == NULL) {
        cout << "No hay proveedores en espera.\n";
        return;
    }
    NodoProveedor* actual = frente;
    int turno = 1;
    while (actual != NULL) {
        cout << "Turno " << turno++ << ": " << actual->nombre
             << " | " << actual->tipo_mercancia << "\n";
        actual = actual->siguiente;
    }
}


void guardarDatos() {
    ofstream archivo("inventario.txt");
    NodoProducto* actual = cabeza;
    while (actual != NULL) {
        archivo << actual->id            << "|"
                << actual->nombre        << "|"
                << actual->tipo          << "|"
                << actual->cantidad      << "|"
                << actual->precio        << "|"
                << actual->estado        << "|"
                << actual->fecha_ingreso << "\n";
        actual = actual->siguiente;
    }
    archivo.close();
    cout << "Datos guardados en inventario.txt\n";
}

void cargarDatos() {
    ifstream archivo("inventario.txt");
    if (!archivo.is_open()) return;

    string linea;
    while (getline(archivo, linea)) {
        NodoProducto* nuevo = new NodoProducto();
        string campos[7];
        int campo = 0;
        int pos   = 0;

        for (int i = 0; i <= (int)linea.size(); i++) {
            if (i == (int)linea.size() || linea[i] == '|') {
                campos[campo++] = linea.substr(pos, i - pos);
                pos = i + 1;
            }
        }

        nuevo->id            = atoi(campos[0].c_str());
        nuevo->nombre        = campos[1];
        nuevo->tipo          = campos[2];
        nuevo->cantidad      = atoi(campos[3].c_str());
        nuevo->precio        = atof(campos[4].c_str());
        nuevo->estado        = campos[5];
        nuevo->fecha_ingreso = campos[6];
        nuevo->siguiente     = NULL;

        if (cabeza == NULL) {
            cabeza = nuevo;
        } else {
            NodoProducto* actual = cabeza;
            while (actual->siguiente != NULL) actual = actual->siguiente;
            actual->siguiente = nuevo;
        }
    }
    archivo.close();
}


void menuInventario() {
    int op;
    do {
        cout << "\n====== MODULO INVENTARIO ======\n";
        cout << "1. Insertar producto\n";
        cout << "2. Buscar producto\n";
        cout << "3. Modificar estado\n";
        cout << "4. Eliminar producto\n";
        cout << "5. Mostrar inventario\n";
        cout << "6. Deshacer ultima accion\n";
        cout << "7. Ver pila de acciones\n";
        cout << "0. Volver\n";
        cout << "Opcion: "; cin >> op;

        if      (op == 1) insertarProducto();
        else if (op == 2) buscarProducto();
        else if (op == 3) modificarEstado();
        else if (op == 4) eliminarProducto();
        else if (op == 5) mostrarInventario();
        else if (op == 6) deshacerUltimo();
        else if (op == 7) mostrarPila();
        else if (op != 0) cout << "Opcion invalida.\n";
    } while (op != 0);
}

void menuProveedores() {
    int op;
    do {
        cout << "\n====== MODULO PROVEEDORES ======\n";
        cout << "1. Registrar proveedor\n";
        cout << "2. Atender siguiente proveedor\n";
        cout << "3. Ver cola de espera\n";
        cout << "0. Volver\n";
        cout << "Opcion: "; cin >> op;

        if      (op == 1) encolarProveedor();
        else if (op == 2) atenderProveedor();
        else if (op == 3) mostrarCola();
        else if (op != 0) cout << "Opcion invalida.\n";
    } while (op != 0);
}

int main() {
    cargarDatos();

    int op;
    do {
        cout << "  SISTEMA DE GESTION - MATIZADOS VIRGEN CARMEN\n";
        cout << "  1. Modulo Inventario \n";
        cout << "  2. Modulo Proveedores \n";
        cout << "  3. Guardar datos\n";
        cout << "  0. Salir\n";
        cout << "Opcion: "; cin >> op;

        if      (op == 1) menuInventario();
        else if (op == 2) menuProveedores();
        else if (op == 3) guardarDatos();
        else if (op != 0) cout << "Opcion invalida.\n";
    } while (op != 0);

    guardarDatos();
    cout << "Sistema cerrado. Hasta luego.\n";
    return 0;
}
