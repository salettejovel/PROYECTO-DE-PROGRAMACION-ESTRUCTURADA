#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <windows.h>
#include <fstream>
#include <sstream>

using namespace std;

int opcion, opcionCat;
int totalLibros = 0;
int totalEstudiantes = 0;
int anioActual = 2026;

vector<string> libroCodigo;
vector<string> libroTitulo;
vector<string> libroAutor;
vector<int> libroAnio;
vector<string> libroCategoria;
vector<int> libroEjemplares;
vector<int> libroVecesPrestado;

vector<string> estudianteNombre;
vector<string> estudianteApellidos;
vector<string> estudianteCarnet;

int totalPrestamos = 0;
vector<string> prestamoCarnet;
vector<string> prestamoCodigo;

void mostrarMenu();
void registrarLibro();
void registrarEstudiante();
void consultarLibros();
void consultarEstudiantes();
void realizarPrestamo();
void devolverLibro();
void modificarLibro();
void eliminarLibro();
void modificarEstudiante();
void eliminarEstudiante();
void agregarStock();
void mostrarReportes();
void guardarReporte(string reporte);
void verReportesGuardados();
void reporteLibrosExistencias();
void reporteLibrosMasPrestados();
void reporteLibrosPorCategoria();
void reporteRegistrosSistema();
void reporteEstudiantesPrestamosActivos();

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    system("cls");

    do {
        mostrarMenu();

        cout << "Seleccione una opción (1-13): ";
        cin >> opcion;

        cin.clear();
        cin.ignore(1000, '\n');
        system("cls");

        switch (opcion) {
            case 1:
                registrarLibro();
                break;
            case 2:
                registrarEstudiante();
                break;
            case 3:
                consultarLibros();
                break;
            case 4:
                consultarEstudiantes();
                break;
            case 5:
                modificarLibro();
                break;
            case 6:
                eliminarLibro();
                break;
            case 7:
                modificarEstudiante();
                break;
            case 8:
                eliminarEstudiante();
                break;
            case 9:
                realizarPrestamo();
                break;
            case 10:
                devolverLibro();
                break;
            case 11:
                agregarStock();
                break;
            case 12:
                mostrarReportes();
                break;
            case 13:
                system("cls");
                cout << "\n[INFO] Saliendo del sistema...\n";
                break;
            default:
                system("cls");
                cout << "\n[ERROR] Opción no válida.\n";
                system("pause");
                system("cls");
        }
    } while (opcion != 13);
    return 0;
}

void mostrarMenu() {
    system("cls");
    cout << "\n========================================";
    cout << "\n    SISTEMA DE GESTIÓN BIBLIOTECARIA    ";
    cout << "\n========================================\n";
    cout << "1. Registrar libro\n";
    cout << "2. Registrar estudiante\n";
    cout << "3. Consultar libros\n";
    cout << "4. Consultar estudiantes\n";
    cout << "5. Modificar libro\n";
    cout << "6. Eliminar libro\n";
    cout << "7. Modificar estudiante\n";
    cout << "8. Eliminar estudiante\n";
    cout << "9. Registrar préstamo\n";
    cout << "10. Devolver libro\n";
    cout << "11. Agregar Stock a un Libro\n";
    cout << "12. Mostrar reportes\n";
    cout << "13. Salir";
    cout << "\n========================================\n";
}

void registrarLibro() {
    inicioRegistrarLibro:
    system("cls");
    cout << "\n=== REGISTRO DE NUEVO LIBRO ===\n";
    string codigo, titulo, autor, categoria;
    int anio = 0;
    int ejemplares = 0;
    bool codigoRepetido = false;

    do {
        codigoRepetido = false;
        cout << "Ingrese el código del libro: ";
        getline(cin, codigo);

        if (codigo.empty()) {
            cout << "[ERROR] El código no puede estar vacío.\n";
            system("pause");
            system("cls");
            goto inicioRegistrarLibro;
        } else {
            for (int i = 0; i < totalLibros; ++i) {
                if (libroCodigo[i] == codigo) {
                    cout << "[ERROR] El código del libro ya está registrado (repetido).\n";
                    codigoRepetido = true;
                    system("pause");
                    system("cls");
                    goto inicioRegistrarLibro;
                }
            }
        }
    } while (codigo.empty() || codigoRepetido);

    do {
        cout << "Ingrese el título: ";
        getline(cin, titulo);

        if (titulo.empty()) {
            cout << "[ERROR] El título no puede estar vacío.\n";
            system("pause");
            system("cls");
            goto inicioRegistrarLibro;
        }
    } while (titulo.empty());

    do {
        cout << "Ingrese el autor: ";
        getline(cin, autor);

        if (autor.empty()) {
            cout << "[ERROR] El autor no puede estar vacío.\n";
            system("pause");
            system("cls");
            goto inicioRegistrarLibro;
        }
    } while (autor.empty());

    do {
        cout << "Ingrese el año de publicación: ";
        cin >> anio;
        cin.clear();
        cin.ignore(1000, '\n');

        if (anio <= 0 || anio > anioActual) {
            cout << "[ERROR] Ingrese un año válido (entre 1 y " << anioActual << ").\n";
            system("pause");
            system("cls");
            goto inicioRegistrarLibro;
        }
    } while (anio <= 0 || anio > anioActual);

    do {
        cout << "\nSeleccione la categoría del libro:\n";
        cout << "1. Ficción\n";
        cout << "2. No Ficción\n";
        cout << "3. Ciencia\n";
        cout << "4. Historia\n";
        cout << "5. Tecnología\n";
        cout << "6. Otra\n";
        cout << "Ingrese una opción (1-6): ";
        cin >> opcionCat;
        cin.clear();
        cin.ignore(1000, '\n');

        switch (opcionCat) {
            case 1: categoria = "Ficción"; break;
            case 2: categoria = "No Ficción"; break;
            case 3: categoria = "Ciencia"; break;
            case 4: categoria = "Historia"; break;
            case 5: categoria = "Tecnología"; break;
            case 6: categoria = "Otra"; break;
            default:
                cout << "[ERROR] Debe elegir un número del 1 al 6.\n";
                system("pause");
                system("cls");
                goto inicioRegistrarLibro;
        }
    } while (opcionCat < 1 || opcionCat > 6);

    do {
        cout << "Ingrese la cantidad de ejemplares: ";
        cin >> ejemplares;
        cin.clear();
        cin.ignore(1000, '\n');

        if (ejemplares <= 0) {
            cout << "[ERROR] La cantidad debe ser mayor a cero.\n";
            system("pause");
            system("cls");
            goto inicioRegistrarLibro;
        }
    } while (ejemplares <= 0);

    libroCodigo.push_back(codigo);
    libroTitulo.push_back(titulo);
    libroAutor.push_back(autor);
    libroAnio.push_back(anio);
    libroCategoria.push_back(categoria);
    libroEjemplares.push_back(ejemplares);
    libroVecesPrestado.push_back(0);
    totalLibros++;

    system("cls");
    cout << "\n[INFO] ¡Libro registrado exitosamente!\n";

    system("pause");
    system("cls");
}

void registrarEstudiante() {
    inicioRegistrarEstudiante:
    system("cls");
    cout << "\n=== REGISTRO DE NUEVO ESTUDIANTE ===\n";
    string nombre, apellidos, carnet;
    bool carnetRepetido = false;

    do {
        cout << "Ingrese los nombres del estudiante: ";
        getline(cin, nombre);

        if (nombre.empty()) {
            cout << "[ERROR] El nombre no puede estar vacío.\n";
            system("pause");
            system("cls");
            goto inicioRegistrarEstudiante;
        }
    } while (nombre.empty());

    do {
        cout << "Ingrese los apellidos del estudiante: ";
        getline(cin, apellidos);

        if (apellidos.empty()) {
            cout << "[ERROR] Los apellidos no pueden estar vacíos.\n";
            system("pause");
            system("cls");
            goto inicioRegistrarEstudiante;
        }
    } while (apellidos.empty());

    do {
        carnetRepetido = false;
        cout << "Ingrese el carnet del estudiante: ";
        getline(cin, carnet);

        if (carnet.empty()) {
            cout << "[ERROR] El carnet no puede estar vacío.\n";
            system("pause");
            system("cls");
            goto inicioRegistrarEstudiante;
        } else {
            for (int i = 0; i < totalEstudiantes; ++i) {
                if (estudianteCarnet[i] == carnet) {
                    cout << "[ERROR] El carnet del estudiante ya está registrado (repetido).\n";
                    carnetRepetido = true;
                    system("pause");
                    system("cls");
                    goto inicioRegistrarEstudiante;
                }
            }
        }
    } while (carnet.empty() || carnetRepetido);

    estudianteNombre.push_back(nombre);
    estudianteApellidos.push_back(apellidos);
    estudianteCarnet.push_back(carnet);
    totalEstudiantes++;

    system("cls");
    cout << "\n[INFO] ¡Estudiante registrado exitosamente!\n";

    system("pause");
    system("cls");
}

void consultarLibros() {
    system("cls");
    if (totalLibros > 0) {
        cout << "\n=== CONSULTA DE LIBROS REGISTRADOS ===\n";
        cout << "----------------------------------------\n";
        for (int i = 0; i < totalLibros; ++i) {
            cout << "[Libro #" << (i + 1) << "]\n";
            cout << "Código:     " << libroCodigo[i] << "\n";
            cout << "Título:     " << libroTitulo[i] << "\n";
            cout << "Autor:      " << libroAutor[i] << "\n";
            cout << "Año:        " << libroAnio[i] << "\n";
            cout << "Categoría:  " << libroCategoria[i] << "\n";
            cout << "Ejemplares: " << libroEjemplares[i] << "\n";
            cout << "----------------------------------------\n";
        }
    } else {
        cout << "\n[INFO] No hay libros registrados.\n";
    }
    system("pause");
    system("cls");
}

void consultarEstudiantes() {
    system("cls");
    if (totalEstudiantes > 0) {
        cout << "\n=== CONSULTA DE ESTUDIANTES REGISTRADOS ===\n";
        cout << "------------------------------------------\n";
        for (int i = 0; i < totalEstudiantes; ++i) {
            cout << "[Estudiante #" << (i + 1) << "]\n";
            cout << "Nombres:    " << estudianteNombre[i] << "\n";
            cout << "Apellidos:  " << estudianteApellidos[i] << "\n";
            cout << "Carnet:     " << estudianteCarnet[i] << "\n";
            cout << "------------------------------------------\n";
        }
    } else {
        cout << "\n[INFO] No hay estudiantes registrados.\n";
    }
    system("pause");
    system("cls");
}

void modificarLibro() {
    system("cls");
    if (totalLibros == 0) {
        cout << "\n[INFO] No hay libros registrados para modificar.\n";
        system("pause");
        system("cls");
        return;
    }

    inicioModificarLibro:
    system("cls");
    string codigoBusqueda;
    cout << "\n=== MODIFICAR LIBRO ===\n";
    cout << "Ingrese el código del libro a modificar: ";
    getline(cin, codigoBusqueda);

    int indice = -1;
    for (int i = 0; i < totalLibros; ++i) {
        if (libroCodigo[i] == codigoBusqueda) {
            indice = i;
            break;
        }
    }

    if (indice == -1) {
        system("cls");
        cout << "\n[ERROR] No se encontró ningún libro con el código proporcionado.\n";
        system("pause");
        system("cls");
        return;
    } else {
        system("cls");
        cout << "\n--- Ingrese los nuevos datos del libro ---\n";

        do {
            cout << "Nuevo título: ";
            getline(cin, libroTitulo[indice]);
            if (libroTitulo[indice].empty()) {
                cout << "[ERROR] El título no puede estar vacío.\n";
                system("pause");
                system("cls");
                goto inicioModificarLibro;
            }
        } while (libroTitulo[indice].empty());

        do {
            cout << "Nuevo autor: ";
            getline(cin, libroAutor[indice]);
            if (libroAutor[indice].empty()) {
                cout << "[ERROR] El autor no puede estar vacío.\n";
                system("pause");
                system("cls");
                goto inicioModificarLibro;
            }
        } while (libroAutor[indice].empty());

        do {
            cout << "Nuevo año de publicación: ";
            cin >> libroAnio[indice];
            cin.clear();
            cin.ignore(1000, '\n');
            if (libroAnio[indice] <= 0 || libroAnio[indice] > anioActual) {
                cout << "[ERROR] Ingrese un año válido.\n";
                system("pause");
                system("cls");
                goto inicioModificarLibro;
            }
        } while (libroAnio[indice] <= 0 || libroAnio[indice] > anioActual);

        do {
            cout << "\nSeleccione la nueva categoría:\n";
            cout << "1. Ficción\n2. No Ficción\n3. Ciencia\n4. Historia\n5. Tecnología\n6. Otra\n";
            cout << "Opción: ";
            cin >> opcionCat;
            cin.clear();
            cin.ignore(1000, '\n');

            switch (opcionCat) {
                case 1: libroCategoria[indice] = "Ficción"; break;
                case 2: libroCategoria[indice] = "No Ficción"; break;
                case 3: libroCategoria[indice] = "Ciencia"; break;
                case 4: libroCategoria[indice] = "Historia"; break;
                case 5: libroCategoria[indice] = "Tecnología"; break;
                case 6: libroCategoria[indice] = "Otra"; break;
                default:
                    cout << "[ERROR] Opción no válida.\n";
                    system("pause");
                    system("cls");
                    goto inicioModificarLibro;
            }
        } while (opcionCat < 1 || opcionCat > 6);

        do {
            cout << "Nueva cantidad de ejemplares: ";
            cin >> libroEjemplares[indice];
            cin.clear();
            cin.ignore(1000, '\n');
            if (libroEjemplares[indice] <= 0) {
                cout << "[ERROR] La cantidad debe ser mayor a cero.\n";
                system("pause");
                system("cls");
                goto inicioModificarLibro;
            }
        } while (libroEjemplares[indice] <= 0);

        system("cls");
        cout << "\n[INFO] ¡Libro modificado exitosamente!\n";
    }

    system("pause");
    system("cls");
}

void eliminarLibro() {
    system("cls");
    if (totalLibros == 0) {
        cout << "\n[INFO] No hay libros registrados para eliminar.\n";
        system("pause");
        system("cls");
        return;
    }

    string codigoBusqueda;
    cout << "\n=== ELIMINAR LIBRO ===\n";
    cout << "Ingrese el código del libro a eliminar: ";
    getline(cin, codigoBusqueda);

    int indice = -1;
    for (int i = 0; i < totalLibros; ++i) {
        if (libroCodigo[i] == codigoBusqueda) {
            indice = i;
            break;
        }
    }

    if (indice == -1) {
        system("cls");
        cout << "\n[ERROR] No se encontró ningún libro con el código proporcionado.\n";
        system("pause");
        system("cls");
        return;
    } else {
        libroCodigo.erase(libroCodigo.begin() + indice);
        libroTitulo.erase(libroTitulo.begin() + indice);
        libroAutor.erase(libroAutor.begin() + indice);
        libroAnio.erase(libroAnio.begin() + indice);
        libroCategoria.erase(libroCategoria.begin() + indice);
        libroEjemplares.erase(libroEjemplares.begin() + indice);
        libroVecesPrestado.erase(libroVecesPrestado.begin() + indice);
        totalLibros--;

        system("cls");
        cout << "\n[INFO] ¡Libro eliminado exitosamente!\n";
    }

    system("pause");
    system("cls");
}

void modificarEstudiante() {
    system("cls");
    if (totalEstudiantes == 0) {
        cout << "\n[INFO] No hay estudiantes registrados para modificar.\n";
        system("pause");
        system("cls");
        return;
    }

    inicioModificarEstudiante:
    system("cls");
    string carnetBusqueda;
    cout << "\n=== MODIFICAR ESTUDIANTE ===\n";
    cout << "Ingrese el carnet del estudiante a modificar: ";
    getline(cin, carnetBusqueda);

    int indice = -1;
    for (int i = 0; i < totalEstudiantes; ++i) {
        if (estudianteCarnet[i] == carnetBusqueda) {
            indice = i;
            break;
        }
    }

    if (indice == -1) {
        system("cls");
        cout << "\n[ERROR] No se encontró ningún estudiante con el carnet proporcionado.\n";
        system("pause");
        system("cls");
        return;
    } else {
        system("cls");
        cout << "\n--- Ingrese los nuevos datos del estudiante ---\n";

        do {
            cout << "Nuevos nombres: ";
            getline(cin, estudianteNombre[indice]);
            if (estudianteNombre[indice].empty()) {
                cout << "[ERROR] El nombre no puede estar vacío.\n";
                system("pause");
                system("cls");
                goto inicioModificarEstudiante;
            }
        } while (estudianteNombre[indice].empty());

        do {
            cout << "Nuevos apellidos: ";
            getline(cin, estudianteApellidos[indice]);
            if (estudianteApellidos[indice].empty()) {
                cout << "[ERROR] Los apellidos no pueden estar vacíos.\n";
                system("pause");
                system("cls");
                goto inicioModificarEstudiante;
            }
        } while (estudianteApellidos[indice].empty());

        system("cls");
        cout << "\n[INFO] ¡Estudiante modificado exitosamente!\n";
    }

    system("pause");
    system("cls");
}

void eliminarEstudiante() {
    system("cls");
    if (totalEstudiantes == 0) {
        cout << "\n[INFO] No hay estudiantes registrados para eliminar.\n";
        system("pause");
        system("cls");
        return;
    }

    string carnetBusqueda;
    cout << "\n=== ELIMINAR ESTUDIANTE ===\n";
    cout << "Ingrese el carnet del estudiante a eliminar: ";
    getline(cin, carnetBusqueda);

    int indice = -1;
    for (int i = 0; i < totalEstudiantes; ++i) {
        if (estudianteCarnet[i] == carnetBusqueda) {
            indice = i;
            break;
        }
    }

    if (indice == -1) {
        system("cls");
        cout << "\n[ERROR] No se encontró ningún estudiante con el carnet proporcionado.\n";
        system("pause");
        system("cls");
        return;
    } else {
        estudianteNombre.erase(estudianteNombre.begin() + indice);
        estudianteApellidos.erase(estudianteApellidos.begin() + indice);
        estudianteCarnet.erase(estudianteCarnet.begin() + indice);
        totalEstudiantes--;

        system("cls");
        cout << "\n[INFO] ¡Estudiante eliminado exitosamente!\n";
    }

    system("pause");
    system("cls");
}

void realizarPrestamo() {
    system("cls");
    if (totalEstudiantes == 0 || totalLibros == 0) {
        cout << "\n[INFO] No hay estudiantes o libros para realizar el préstamo.\n";
        system("pause");
        system("cls");
        return;
    }

    inicioRegistrarPrestamo:
    system("cls");
    cout << "\n=== REGISTRAR PRÉSTAMO ===\n";
    string carnetBusqueda, codigoBusqueda;

    do {
        cout << "Ingrese el carnet del estudiante: ";
        getline(cin, carnetBusqueda);

        if (carnetBusqueda.empty()) {
            cout << "[ERROR] El carnet no puede estar vacío.\n";
            system("pause");
            system("cls");
            goto inicioRegistrarPrestamo;
        }
    } while (carnetBusqueda.empty());

    do {
        cout << "Ingrese el código del libro: ";
        getline(cin, codigoBusqueda);

        if (codigoBusqueda.empty()) {
            cout << "[ERROR] El código no puede estar vacío.\n";
            system("pause");
            system("cls");
            goto inicioRegistrarPrestamo;
        }
    } while (codigoBusqueda.empty());

    int indiceEstudiante = -1;
    for (int i = 0; i < totalEstudiantes; ++i) {
        if (estudianteCarnet[i] == carnetBusqueda) {
            indiceEstudiante = i;
            break;
        }
    }

    int indiceLibro = -1;
    for (int i = 0; i < totalLibros; ++i) {
        if (libroCodigo[i] == codigoBusqueda) {
            indiceLibro = i;
            break;
        }
    }

    if (indiceEstudiante == -1 || indiceLibro == -1) {
        system("cls");
        cout << "\n[ERROR] No se encontró al estudiante o al libro con los datos proporcionados.\n";
        system("pause");
        system("cls");
        return;
    }

    if (libroEjemplares[indiceLibro] <= 0) {
        system("cls");
        cout << "\n[ERROR] No hay ejemplares disponibles de '" << libroTitulo[indiceLibro] << "'.\n";
        system("pause");
        system("cls");
        return;
    }

    for (int i = 0; i < totalPrestamos; ++i) {
        if (prestamoCarnet[i] == carnetBusqueda && prestamoCodigo[i] == codigoBusqueda) {
            system("cls");
            cout << "\n[ERROR] El estudiante ya tiene un préstamo activo de este libro.\n";
            system("pause");
            system("cls");
            return;
        }
    }

    prestamoCarnet.push_back(carnetBusqueda);
    prestamoCodigo.push_back(codigoBusqueda);
    totalPrestamos++;

    libroEjemplares[indiceLibro]--;
    libroVecesPrestado[indiceLibro]++;

    system("cls");
    cout << "\n[INFO] ¡Préstamo registrado exitosamente!\n";
    cout << "-----------------------------------------\n";
    cout << "Estudiante: \n";
    cout << "Nombres:   " << estudianteNombre[indiceEstudiante] << "\n";
    cout << "Apellidos: " << estudianteApellidos[indiceEstudiante] << "\n";
    cout << "Carnet:    " << estudianteCarnet[indiceEstudiante];
    cout << "\n-----------------------------------------\n";
    cout << "Libro: \n";
    cout << "Título:     " << libroTitulo[indiceLibro] << "\n";
    cout << "Código:     " << libroCodigo[indiceLibro] << "\n";
    cout << "Autor:      " << libroAutor[indiceLibro] << "\n";
    cout << "Año:        " << libroAnio[indiceLibro] << "\n";
    cout << "Categoría:  " << libroCategoria[indiceLibro] << "\n";
    cout << "Ejemplares disponibles: " << libroEjemplares[indiceLibro];
    cout << "\n-----------------------------------------\n";

    system("pause");
    system("cls");
}

void devolverLibro() {
    system("cls");
    if (totalPrestamos == 0) {
        cout << "\n[INFO] No hay préstamos activos para devolver.\n";
        system("pause");
        system("cls");
        return;
    }

    inicioDevolverLibro:
    system("cls");
    cout << "\n=== DEVOLUCIÓN DE LIBRO ===\n";
    string carnetBusqueda, codigoBusqueda;

    do {
        cout << "Ingrese el carnet del estudiante: ";
        getline(cin, carnetBusqueda);

        if (carnetBusqueda.empty()) {
            cout << "[ERROR] El carnet no puede estar vacío.\n";
            system("pause");
            system("cls");
            goto inicioDevolverLibro;
        }
    } while (carnetBusqueda.empty());

    do {
        cout << "Ingrese el código del libro a devolver: ";
        getline(cin, codigoBusqueda);

        if (codigoBusqueda.empty()) {
            cout << "[ERROR] El código no puede estar vacío.\n";
            system("pause");
            system("cls");
            goto inicioDevolverLibro;
        }
    } while (codigoBusqueda.empty());

    int indicePrestamo = -1;
    for (int i = 0; i < totalPrestamos; ++i) {
        if (prestamoCarnet[i] == carnetBusqueda && prestamoCodigo[i] == codigoBusqueda) {
            indicePrestamo = i;
            break;
        }
    }

    if (indicePrestamo == -1) {
        system("cls");
        cout << "\n[ERROR] No existe un préstamo activo con el carnet y código proporcionados.\n";
        system("pause");
        system("cls");
        return;
    }

    int indiceEstudiante = -1;
    for (int i = 0; i < totalEstudiantes; ++i) {
        if (estudianteCarnet[i] == carnetBusqueda) {
            indiceEstudiante = i;
            break;
        }
    }

    int indiceLibro = -1;
    for (int i = 0; i < totalLibros; ++i) {
        if (libroCodigo[i] == codigoBusqueda) {
            indiceLibro = i;
            break;
        }
    }

    prestamoCarnet.erase(prestamoCarnet.begin() + indicePrestamo);
    prestamoCodigo.erase(prestamoCodigo.begin() + indicePrestamo);
    totalPrestamos--;

    system("cls");
    cout << "\n[INFO] ¡Libro devuelto exitosamente!\n";
    if (indiceEstudiante != -1) {
        cout << "Estudiante: " << estudianteNombre[indiceEstudiante] << " " << estudianteApellidos[indiceEstudiante] << "\n";
    }
    if (indiceLibro != -1) {
        libroEjemplares[indiceLibro]++;
        cout << "Libro:      " << libroTitulo[indiceLibro] << " (Código: " << libroCodigo[indiceLibro] << ")\n";
        cout << "Ejemplares actuales disponibles: " << libroEjemplares[indiceLibro] << "\n";
    }

    system("pause");
    system("cls");
}

void agregarStock() {
    system("cls");
    if (totalLibros == 0) {
        cout << "\n[INFO] No hay libros registrados para gestionar stock.\n";
        system("pause");
        system("cls");
        return;
    }

    inicioAgregarStock:
    system("cls");
    string codigoBusqueda;
    cout << "\n=== AGREGAR STOCK A UN LIBRO ===\n";
    cout << "Ingrese el código del libro: ";
    getline(cin, codigoBusqueda);

    int indice = -1;

    for (int i = 0; i < totalLibros; ++i) {
        if (libroCodigo[i] == codigoBusqueda) {
            indice = i;
            break;
        }
    }

    if (indice == -1) {
        system("cls");
        cout << "\n[ERROR] No se encontró ningún libro con el código proporcionado.\n";
        system("pause");
        system("cls");
        return;
    } else {
        int nuevosEjemplares = 0;
        system("cls");
        cout << "\n=== AGREGAR STOCK A UN LIBRO ===\n";
        cout << "\nLibro encontrado: " << libroTitulo[indice] << "\n";
        cout << "Stock actual: " << libroEjemplares[indice] << " ejemplares.\n";

        do {
            cout << "\nIngrese la cantidad de libros nuevos a agregar al stock: ";
            cin >> nuevosEjemplares;
            cin.clear();
            cin.ignore(1000, '\n');

            if (nuevosEjemplares <= 0) {
                cout << "[ERROR] La cantidad a agregar debe ser mayor a cero.\n";
                system("pause");
                system("cls");
                goto inicioAgregarStock;
            }
        } while (nuevosEjemplares <= 0);

        libroEjemplares[indice] += nuevosEjemplares;

        system("cls");
        cout << "\n[INFO] ¡Stock actualizado exitosamente!\n";
        cout << "El nuevo stock de '" << libroTitulo[indice] << "' es de " << libroEjemplares[indice] << " ejemplares.\n";
    }

    system("pause");
    system("cls");
}

void guardarReporte(string reporte) {
    int numero = 1;
    string nombreArchivo;

    while (true) {
        stringstream nombreSS;
        nombreSS << "reportes_guardados_" << numero << ".txt";
        nombreArchivo = nombreSS.str();

        ifstream verificar(nombreArchivo.c_str());
        if (!verificar.is_open()) {
            break;
        }
        verificar.close();
        numero++;
    }

    ofstream archivo(nombreArchivo.c_str());
    if (archivo.is_open()) {
        archivo << reporte;
        archivo << "========================================\n";
        archivo.close();
        cout << "\n[INFO] Reporte guardado en '" << nombreArchivo << "'.\n";
    } else {
        cout << "\n[ERROR] No se pudo guardar el reporte.\n";
    }
}

void verReportesGuardados() {
    system("cls");
    cout << "\n=== REPORTES GUARDADOS ===\n";

    int numero = 1;
    bool hayReportes = false;

    while (true) {
        stringstream nombreSS;
        nombreSS << "reportes_guardados_" << numero << ".txt";
        string nombreArchivo = nombreSS.str();

        ifstream archivo(nombreArchivo.c_str());
        if (!archivo.is_open()) {
            break;
        }

        hayReportes = true;
        cout << "\n--- Reporte #" << numero << " (" << nombreArchivo << ") ---\n";
        string linea;
        while (getline(archivo, linea)) {
            cout << linea << "\n";
        }
        archivo.close();
        numero++;
    }

    if (!hayReportes) {
        cout << "\n[INFO] Aún no hay reportes guardados.\n";
    }

    system("pause");
    system("cls");
}

void reporteLibrosExistencias() {
    system("cls");
    stringstream ss;
    ss << "\n=== REPORTE: LIBROS EN EXISTENCIAS ===\n";
    ss << "----------------------------------------\n";

    int librosConStock = 0;
    int totalEjemplaresStock = 0;

    for (int i = 0; i < totalLibros; ++i) {
        if (libroEjemplares[i] > 0) {
            ss << "Código:      " << libroCodigo[i] << "\n";
            ss << "Título:      " << libroTitulo[i] << "\n";
            ss << "Autor:       " << libroAutor[i] << "\n";
            ss << "Categoría:   " << libroCategoria[i] << "\n";
            ss << "Existencias: " << libroEjemplares[i] << "\n";
            ss << "----------------------------------------\n";
            librosConStock++;
            totalEjemplaresStock += libroEjemplares[i];
        }
    }

    if (librosConStock == 0) {
        ss << "[INFO] No hay libros en existencias actualmente.\n";
    } else {
        ss << "Total de títulos en existencia:  " << librosConStock << "\n";
        ss << "Total de ejemplares disponibles: " << totalEjemplaresStock << "\n";
    }

    cout << ss.str();
    guardarReporte(ss.str());
    system("pause");
    system("cls");
}

void reporteLibrosMasPrestados() {
    system("cls");
    stringstream ss;
    ss << "\n=== REPORTE: LIBROS MÁS PRESTADOS ===\n";
    ss << "----------------------------------------\n";

    vector<int> indices;
    for (int i = 0; i < totalLibros; ++i) {
        if (libroVecesPrestado[i] > 0) {
            indices.push_back(i);
        }
    }

    if (indices.empty()) {
        ss << "[INFO] Aún no se han registrado préstamos de libros.\n";
    } else {
        for (size_t i = 0; i < indices.size(); ++i) {
            for (size_t j = 0; j + 1 < indices.size() - i; ++j) {
                if (libroVecesPrestado[indices[j]] < libroVecesPrestado[indices[j + 1]]) {
                    int temp = indices[j];
                    indices[j] = indices[j + 1];
                    indices[j + 1] = temp;
                }
            }
        }

        for (size_t i = 0; i < indices.size(); ++i) {
            int idx = indices[i];
            ss << (i + 1) << ". " << libroTitulo[idx] << " (Código: " << libroCodigo[idx] << ")\n";
            ss << "   Autor: " << libroAutor[idx] << " | Veces prestado: " << libroVecesPrestado[idx] << "\n";
            ss << "----------------------------------------\n";
        }
    }

    cout << ss.str();
    guardarReporte(ss.str());
    system("pause");
    system("cls");
}

void reporteLibrosPorCategoria() {
    system("cls");
    string categorias[6] = {"Ficción", "No Ficción", "Ciencia", "Historia", "Tecnología", "Otra"};
    int conteoTitulos[6] = {0, 0, 0, 0, 0, 0};
    int conteoEjemplares[6] = {0, 0, 0, 0, 0, 0};

    for (int i = 0; i < totalLibros; ++i) {
        for (int c = 0; c < 6; ++c) {
            if (libroCategoria[i] == categorias[c]) {
                conteoTitulos[c]++;
                conteoEjemplares[c] += libroEjemplares[i];
                break;
            }
        }
    }

    stringstream ss;
    ss << "\n=== REPORTE: LIBROS POR CATEGORÍA ===\n";
    ss << "----------------------------------------\n";
    for (int c = 0; c < 6; ++c) {
        ss << categorias[c] << ": " << conteoTitulos[c] << " libro(s) | "
           << conteoEjemplares[c] << " ejemplar(es) en stock\n";
    }
    ss << "----------------------------------------\n";

    cout << ss.str();
    guardarReporte(ss.str());
    system("pause");
    system("cls");
}

void reporteRegistrosSistema() {
    system("cls");
    int totalRegistros = totalLibros + totalEstudiantes + totalPrestamos;

    stringstream ss;
    ss << "\n=== REPORTE: REGISTROS EN EL SISTEMA ===\n";
    ss << "----------------------------------------\n";
    ss << "Libros registrados:      " << totalLibros << "\n";
    ss << "Estudiantes registrados: " << totalEstudiantes << "\n";
    ss << "Préstamos activos:       " << totalPrestamos << "\n";
    ss << "----------------------------------------\n";
    ss << "Total de registros:      " << totalRegistros << "\n";

    cout << ss.str();
    guardarReporte(ss.str());
    system("pause");
    system("cls");
}

void reporteEstudiantesPrestamosActivos() {
    system("cls");
    vector<string> carnetsUnicos;
    vector<int> prestamosPorEstudiante;

    for (int i = 0; i < totalPrestamos; ++i) {
        int pos = -1;
        for (size_t j = 0; j < carnetsUnicos.size(); ++j) {
            if (carnetsUnicos[j] == prestamoCarnet[i]) {
                pos = (int)j;
                break;
            }
        }
        if (pos == -1) {
            carnetsUnicos.push_back(prestamoCarnet[i]);
            prestamosPorEstudiante.push_back(1);
        } else {
            prestamosPorEstudiante[pos]++;
        }
    }

    stringstream ss;
    ss << "\n=== REPORTE: ESTUDIANTES CON PRÉSTAMOS ACTIVOS ===\n";
    ss << "--------------------------------------------------\n";
    ss << "Cantidad de estudiantes con préstamos activos: " << carnetsUnicos.size() << "\n";

    if (!carnetsUnicos.empty()) {
        ss << "--------------------------------------------------\n";
        for (size_t i = 0; i < carnetsUnicos.size(); ++i) {
            string nombreCompleto = "Estudiante no encontrado";
            for (int e = 0; e < totalEstudiantes; ++e) {
                if (estudianteCarnet[e] == carnetsUnicos[i]) {
                    nombreCompleto = estudianteNombre[e] + " " + estudianteApellidos[e];
                    break;
                }
            }
            ss << (i + 1) << ". " << nombreCompleto << " (Carnet: " << carnetsUnicos[i]
               << ") - Préstamos activos: " << prestamosPorEstudiante[i] << "\n";
        }
    }
    ss << "--------------------------------------------------\n";

    cout << ss.str();
    guardarReporte(ss.str());
    system("pause");
    system("cls");
}

void mostrarReportes() {
    int opcionRep = 0;
    do {
        system("cls");
        cout << "\n========================================";
        cout << "\n           MENÚ DE REPORTES             ";
        cout << "\n========================================\n";
        cout << "1. Libros en existencias\n";
        cout << "2. Libros más prestados\n";
        cout << "3. Cantidad de libros por categoría\n";
        cout << "4. Cantidad de registros en el sistema\n";
        cout << "5. Cantidad de estudiantes con préstamos activos\n";
        cout << "6. Ver reportes guardados\n";
        cout << "7. Volver al menú principal";
        cout << "\n========================================\n";
        cout << "Seleccione una opción (1-7): ";

        opcionRep = 0;
        cin >> opcionRep;
        cin.clear();
        cin.ignore(1000, '\n');
        system("cls");

        switch (opcionRep) {
            case 1:
                reporteLibrosExistencias();
                break;
            case 2:
                reporteLibrosMasPrestados();
                break;
            case 3:
                reporteLibrosPorCategoria();
                break;
            case 4:
                reporteRegistrosSistema();
                break;
            case 5:
                reporteEstudiantesPrestamosActivos();
                break;
            case 6:
                verReportesGuardados();
                break;
            case 7:
                system("cls");
                break;
            default:
                system("cls");
                cout << "\n[ERROR] Opción no válida.\n";
                system("pause");
                system("cls");
        }
    } while (opcionRep != 7);
}
