#include <iostream>
#include <string>
#include <iomanip>
#include <stdexcept>
#include <cmath>
#include <cctype>

using namespace std;

// Registro: agrupa todos los datos de un contacto.
struct RegistroContacto {
    string nombres;
    string telefono;
    string correo;
    char categoria = 'O';
    int edad = 0;
    bool favorito = false;
    double minutos = 0.0; // Tiempo estimado de una llamada
};

string nombreCategoria(char codigo) {
    if (codigo == 'F') return "Familia";
    if (codigo == 'T') return "Trabajo";
    return "Otro";
}

// Clase que encapsula el registro.
class Contacto {
private:
    RegistroContacto datos;

public:
    Contacto() = default;
    Contacto(const RegistroContacto& registro) : datos(registro) {}

    string getTelefono() const { return datos.telefono; }
    char getCategoria() const { return datos.categoria; }
    bool esFavorito() const { return datos.favorito; }

    void mostrar() const {
        cout << "Nombre: " << datos.nombres << "\n"
             << "Telefono: " << datos.telefono << "\n"
             << "Correo: " << datos.correo << "\n"
             << "Categoria: " << nombreCategoria(datos.categoria) << "\n"
             << "Edad: " << datos.edad << "\n"
             << "Favorito: " << (datos.favorito ? "Si" : "No") << "\n"
             << "Tiempo estimado de llamada: " << fixed << setprecision(1)
             << datos.minutos << " min\n";
    }
};

// Clase que administra el vector y genera la matriz de resumen.
class Agenda {
private:
    static const int CAPACIDAD = 100;
    Contacto contactos[CAPACIDAD]; // Vector de capacidad fija
    int cantidad = 0;

public:
    bool llena() const { return cantidad == CAPACIDAD; }

    bool existeTelefono(const string& telefono) const {
        for (int i = 0; i < cantidad; i++) {
            if (contactos[i].getTelefono() == telefono) return true;
        }
        return false;
    }

    void registrar(const Contacto& contacto) {
        if (llena()) throw runtime_error("La agenda esta llena.");
        if (existeTelefono(contacto.getTelefono()))
            throw runtime_error("El telefono ya esta registrado.");

        contactos[cantidad] = contacto;
        cantidad++;
    }

    void visualizar() const {
        if (cantidad == 0) {
            cout << "No hay contactos registrados.\n";
            return;
        }
        for (int i = 0; i < cantidad; i++) {
            cout << "\nContacto " << i + 1 << "\n";
            contactos[i].mostrar();
        }
    }

    void consultar(const string& telefono) const {
        for (int i = 0; i < cantidad; i++) {
            if (contactos[i].getTelefono() == telefono) {
                cout << "\nContacto encontrado:\n";
                contactos[i].mostrar();
                return;
            }
        }
        cout << "No se encontro el contacto.\n";
    }

    void reporte() const {
        // Filas: familia, trabajo y otro. Columnas: no favorito y favorito.
        int resumen[3][2] = {};
        for (int i = 0; i < cantidad; i++) {
            int fila = 2;
            if (contactos[i].getCategoria() == 'F') fila = 0;
            else if (contactos[i].getCategoria() == 'T') fila = 1;
            int columna = contactos[i].esFavorito() ? 1 : 0;
            resumen[fila][columna]++;
        }

        string categorias[3] = {"Familia", "Trabajo", "Otro"};
        cout << "\nREPORTE POR CATEGORIA\n"
             << left << setw(14) << "Categoria"
             << right << setw(13) << "No favorito"
             << setw(11) << "Favorito" << setw(9) << "Total" << "\n";
        for (int i = 0; i < 3; i++) {
            cout << left << setw(14) << categorias[i]
                 << right << setw(13) << resumen[i][0]
                 << setw(11) << resumen[i][1]
                 << setw(9) << resumen[i][0] + resumen[i][1] << "\n";
        }
        cout << "Total de contactos: " << cantidad << "\n";
    }
};

string leerTexto(const string& mensaje) {
    cout << mensaje;
    string texto;
    if (!getline(cin, texto)) throw runtime_error("Fin de la entrada.");
    return texto;
}

string leerNoVacio(const string& mensaje) {
    while (true) {
        string texto = leerTexto(mensaje);
        if (texto.find_first_not_of(" \t") != string::npos) return texto;
        cout << "Error: escriba un dato.\n";
    }
}

int leerEntero(const string& mensaje, int minimo, int maximo) {
    while (true) {
        string texto = leerTexto(mensaje);
        try {
            size_t posicion;
            int numero = stoi(texto, &posicion); // Conversion de texto a entero
            if (posicion == texto.size() && numero >= minimo && numero <= maximo)
                return numero;
        } catch (const exception&) {
            // Si falla la conversion, se vuelve a solicitar el dato.
        }
        cout << "Error: ingrese un numero entero entre " << minimo
             << " y " << maximo << ".\n";
    }
}

double leerMinutos() {
    while (true) {
        string texto = leerTexto("Tiempo estimado de llamada (minutos, use punto decimal): ");
        try {
            size_t posicion;
            double numero = stod(texto, &posicion); // Conversion a numero real
            if (posicion == texto.size() && isfinite(numero) && numero >= 0)
                return numero;
        } catch (const exception&) {}
        cout << "Error: ingrese un numero real mayor o igual a cero.\n";
    }
}

string leerTelefono(const string& mensaje) {
    while (true) {
        string telefono = leerTexto(mensaje);
        bool valido = telefono.size() >= 7 && telefono.size() <= 15;
        for (char c : telefono) {
            if (c < '0' || c > '9') valido = false;
        }
        if (valido) return telefono;
        cout << "Error: el telefono debe contener de 7 a 15 digitos.\n";
    }
}

string leerCorreo() {
    while (true) {
        string correo = leerTexto("Correo: ");
        size_t arroba = correo.find('@');
        size_t punto = correo.rfind('.');
        if (arroba != string::npos && arroba > 0 &&
            correo.find('@', arroba + 1) == string::npos &&
            punto != string::npos && punto > arroba + 1 &&
            punto < correo.size() - 1 && correo.find_first_of(" \t") == string::npos)
            return correo;
        cout << "Error: ingrese un correo valido.\n";
    }
}

char leerCaracter(const string& mensaje, const string& opciones) {
    while (true) {
        string texto = leerTexto(mensaje);
        if (texto.size() == 1) {
            char c = static_cast<char>(toupper(static_cast<unsigned char>(texto[0])));
            if (opciones.find(c) != string::npos) return c;
        }
        cout << "Error: seleccione una de las letras indicadas.\n";
    }
}

void registrarContacto(Agenda& agenda) {
    if (agenda.llena()) {
        cout << "La agenda esta llena.\n";
        return;
    }

    RegistroContacto datos;
    datos.nombres = leerNoVacio("Nombres: ");
    datos.telefono = leerTelefono("Telefono: ");
    datos.correo = leerCorreo();
    datos.categoria = leerCaracter("Categoria (F: Familia, T: Trabajo, O: Otro): ", "FTO");
    datos.edad = leerEntero("Edad: ", 0, 120);
    datos.favorito = leerCaracter("Favorito (S/N): ", "SN") == 'S';
    datos.minutos = leerMinutos();

    agenda.registrar(Contacto(datos));
    cout << "Contacto registrado correctamente.\n";
}

int main() {
    Agenda agenda;

    try {
        while (true) {
            cout << "\n=== AGENDA TELEFONICA ===\n"
                 << "1. Registrar contacto\n"
                 << "2. Visualizar contactos\n"
                 << "3. Consultar por telefono\n"
                 << "4. Reporte de resumen\n"
                 << "5. Salir\n";

            int opcion = leerEntero("Seleccione una opcion: ", 1, 5);

            if (opcion == 5) {
                cout << "Programa finalizado.\n";
                break;
            }

            if (opcion == 1) {
                try {
                    registrarContacto(agenda);
                } catch (const runtime_error& error) {
                    if (!cin) throw;
                    cout << "Error: " << error.what() << "\n";
                }
            } else if (opcion == 2) {
                agenda.visualizar();
            } else if (opcion == 3) {
                agenda.consultar(leerTelefono("Telefono a consultar: "));
            } else if (opcion == 4) {
                agenda.reporte();
            }
        }
    } catch (const runtime_error& error) {
        cout << "\n" << error.what() << "\n";
        return 1;
    }
    return 0;
}
