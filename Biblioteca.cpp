#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

int opcion;

int obtenerAnioActual() {
    time_t ahora = time(nullptr);
    tm* fechaLocal = localtime(&ahora);
    return fechaLocal->tm_year + 1900;
}

const int anioActual = obtenerAnioActual();

void pausarYLimpiar() {
    cout.flush();
    system("pause");
    system("cls");
}

struct Libro {
    string codigo;
    string titulo;
    string autor;
    string categoria;
    int anio;
    int ejemplares;
};

struct Estudiante {
    string nombre;
    string apellidos;
    string carnet;
};

struct Prestamo {
    string carnet;
    string codigoLibro;
};

struct Devolucion {
    string carnet;
    string codigoLibro;
};

vector<Libro> libros;
vector<Estudiante> estudiantes;
vector<Prestamo> prestamos;
vector<Devolucion> devoluciones;

void mostrarMenu();
void mostrarMenuLibros();
void mostrarMenuEstudiantes();
void menuLibros();
void menuEstudiantes();

void registrarLibro();
void consultarLibros();
void buscarLibroMenu();
void modificarLibro();
void eliminarLibro();

void registrarEstudiante();
void consultarEstudiantes();
void buscarEstudianteMenu();
void modificarEstudiante();
void eliminarEstudiante();

void realizarPrestamo();
void realizarDevolucion();
void consultarPrestamosYDevoluciones();
void agregarStock();

void mostrarMenuReportes();
void menuReportes();
void reporteLibrosSinExistencias();
void reporteLibrosMasPrestados();
void reporteLibrosPorCategoria();
void reporteCantidadEstudiantes();
void reporteUsuariosConPrestamosActivos();

void cargarDatos();
void guardarDatos();
void pausarYLimpiar();

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cargarDatos();

    system("cls");

    do {
        mostrarMenu();

        cout << "Seleccione una opción (1-7): ";
        cin >> opcion;

        cin.clear();
        cin.ignore(1000, '\n');

        switch (opcion) {
            case 1: menuLibros(); break;
            case 2: menuEstudiantes(); break;
            case 3: realizarPrestamo(); break;
            case 4: realizarDevolucion(); break;
            case 5: consultarPrestamosYDevoluciones(); break;
            case 6: menuReportes(); break;
            case 7: cout << "\n[INFO] Saliendo del sistema...\n"; break;
            default: cout << "\n[ERROR] Opción no válida.\n"; break;
        }

        if (opcion != 7) {
            pausarYLimpiar();
        }
    } while (opcion != 7);
    return 0;
}


void mostrarMenu() {
    cout << "\n========================================";
    cout << "\n    SISTEMA DE GESTIÓN BIBLIOTECARIA    ";
    cout << "\n========================================\n";
    cout << "1. Gestionar libros\n";
    cout << "2. Gestionar estudiantes\n";
    cout << "3. Registrar préstamo\n";
    cout << "4. Registrar devolución\n";
    cout << "5. Consultar préstamos y devoluciones\n";
    cout << "6. Mostrar reportes\n";
    cout << "7. Salir";
    cout << "\n========================================\n";
}

void mostrarMenuLibros() {
    cout << "\n========================================";
    cout << "\n           GESTIÓN DE LIBROS            ";
    cout << "\n========================================\n";
    cout << "1. Registrar libro\n";
    cout << "2. Consultar libros\n";
    cout << "3. Buscar libro\n";
    cout << "4. Modificar libro\n";
    cout << "5. Eliminar libro\n";
    cout << "6. Agregar stock a un libro\n";
    cout << "7. Volver al menú principal";
    cout << "\n========================================\n";
}

void menuLibros() {
    int opcionLibros = 0;

    system("cls");

    do {
        mostrarMenuLibros();

        cout << "Seleccione una opción (1-7): ";
        cin >> opcionLibros;

        cin.clear();
        cin.ignore(1000, '\n');

        switch (opcionLibros) {
            case 1: registrarLibro(); break;
            case 2: consultarLibros(); break;
            case 3: buscarLibroMenu(); break;
            case 4: modificarLibro(); break;
            case 5: eliminarLibro(); break;
            case 6: agregarStock(); break;
            case 7: break;
            default: cout << "\n[ERROR] Opción no válida.\n";
        }

        if (opcionLibros != 7) {
            pausarYLimpiar();
        }
    } while (opcionLibros != 7);
}

void mostrarMenuEstudiantes() {
    cout << "\n========================================";
    cout << "\n         GESTIÓN DE ESTUDIANTES         ";
    cout << "\n========================================\n";
    cout << "1. Registrar estudiante\n";
    cout << "2. Consultar estudiantes\n";
    cout << "3. Buscar estudiante\n";
    cout << "4. Modificar estudiante\n";
    cout << "5. Eliminar estudiante\n";
    cout << "6. Volver al menú principal";
    cout << "\n========================================\n";
}

void menuEstudiantes() {
    int opcionEstudiantes = 0;

    system("cls");

    do {
        mostrarMenuEstudiantes();

        cout << "Seleccione una opción (1-6): ";
        cin >> opcionEstudiantes;

        cin.clear();
        cin.ignore(1000, '\n');

        switch (opcionEstudiantes) {
            case 1: registrarEstudiante(); break;
            case 2: consultarEstudiantes(); break;
            case 3: buscarEstudianteMenu(); break;
            case 4: modificarEstudiante(); break;
            case 5: eliminarEstudiante(); break;
            case 6: break;
            default: cout << "\n[ERROR] Opción no válida.\n";
        }

        if (opcionEstudiantes != 6) {
            pausarYLimpiar();
        }
    } while (opcionEstudiantes != 6);
}

void mostrarMenuReportes() {
    cout << "\n========================================";
    cout << "\n             MENÚ DE REPORTES           ";
    cout << "\n========================================\n";
    cout << "1. Ver libros con 0 existencias\n";
    cout << "2. Ver libros más prestados\n";
    cout << "3. Cantidad de libros por categoría\n";
    cout << "4. Cantidad de estudiantes registrados en el sistema\n";
    cout << "5. Cantidad de usuarios con préstamos activos\n";
    cout << "6. Volver al menú principal";
    cout << "\n========================================\n";
}

void menuReportes() {
    int opcionReportes = 0;

    system("cls");

    do {
        mostrarMenuReportes();

        cout << "Seleccione una opción (1-6): ";
        cin >> opcionReportes;

        cin.clear();
        cin.ignore(1000, '\n');

        switch (opcionReportes) {
            case 1: reporteLibrosSinExistencias(); break;
            case 2: reporteLibrosMasPrestados(); break;
            case 3: reporteLibrosPorCategoria(); break;
            case 4: reporteCantidadEstudiantes(); break;
            case 5: reporteUsuariosConPrestamosActivos(); break;
            case 6: break;
            default: cout << "\n[ERROR] Opción no válida.\n";
        }

        if (opcionReportes != 6) {
            pausarYLimpiar();
        }
    } while (opcionReportes != 6);
}

// Funciones de utilería (se usan en varias funciones)
int buscarLibro(string codigo) {
    for (int i = 0; i < libros.size(); ++i) {
        // Si se encuentra un libro, se devuelve su índice
        if (libros[i].codigo == codigo) {
            return i;
        }
    }
    // Si no se encuentra, se devuelve -1
    return -1;
}

int buscarEstudiante(string carnet) {
    for (int i = 0; i < estudiantes.size(); ++i) {
        if (estudiantes[i].carnet == carnet) {
            return i;
        }
    }
    return -1;
}

int buscarPrestamo(string carnet, string codigoLibro) {
    for (int i = 0; i < prestamos.size(); ++i) {
        if (prestamos[i].carnet == carnet && prestamos[i].codigoLibro == codigoLibro) {
            return i;
        }
    }
    return -1;
}

int solicitarTipoModificacion() {
    int opcionModificacion = 0;

    do {
        cout << "\n¿Qué desea modificar?\n";
        cout << "1. Todo el registro\n";
        cout << "2. Un dato específico\n";
        cout << "3. Cancelar\n";
        cout << "Opción: ";
        cin >> opcionModificacion;

        cin.clear();
        cin.ignore(1000, '\n');

        if (opcionModificacion < 1 || opcionModificacion > 3) {
            cout << "[ERROR] Opción no válida.\n";
        }
    } while (opcionModificacion < 1 || opcionModificacion > 3);

    return opcionModificacion;
}

void solicitarCategoriaLibro(string &categoria) {
    int opcionCategoria = 0;

    do {
        cout << "\nSeleccione la categoría del libro:\n";
        cout << "1. Ficción\n";
        cout << "2. No Ficción\n";
        cout << "3. Ciencia\n";
        cout << "4. Historia\n";
        cout << "5. Tecnología\n";
        cout << "6. Otra\n";
        cout << "Ingrese una opción (1-6): ";
        cin >> opcionCategoria;

        cin.clear();
        cin.ignore(1000, '\n');

        switch (opcionCategoria) {
            case 1: categoria = "Ficción"; break;
            case 2: categoria = "No Ficción"; break;
            case 3: categoria = "Ciencia"; break;
            case 4: categoria = "Historia"; break;
            case 5: categoria = "Tecnología"; break;
            case 6: categoria = "Otra"; break;
            default:
                cout << "[ERROR] Debe elegir un número del 1 al 6.\n";
                break;
        }
    } while (opcionCategoria < 1 || opcionCategoria > 6);
}

void solicitarTotalEjemplaresLibro(int indice, Libro &libro) {
    int prestamosActivos = 0;

    for (int i = 0; i < prestamos.size(); ++i) {
        if (prestamos[i].codigoLibro == libros[indice].codigo) {
            prestamosActivos++;
        }
    }

    cout << "Ejemplares totales actuales: " << (libros[indice].ejemplares + prestamosActivos) << "\n";
    cout << "En préstamo: " << prestamosActivos << " | Disponibles: " << libros[indice].ejemplares << "\n";

    int totalEjemplares = 0;

    do {
        cout << "Nueva cantidad total de ejemplares: ";
        cin >> totalEjemplares;

        cin.clear();
        cin.ignore(1000, '\n');

        if (totalEjemplares <= 0) {
            cout << "[ERROR] La cantidad debe ser mayor a cero.\n";
        } else if (totalEjemplares < prestamosActivos) {
            cout << "[ERROR] No puede ser menor a los " << prestamosActivos << " ejemplares en préstamo.\n";
        }
    } while (totalEjemplares <= 0 || totalEjemplares < prestamosActivos);

    libro.ejemplares = totalEjemplares - prestamosActivos;
}

void solicitarNombresEstudiante(string &nombres, string mensaje) {
    do {
        cout << mensaje;
        getline(cin, nombres);

        if (nombres.empty()) {
            cout << "[ERROR] El nombre no puede estar vacío.\n";
        }
    } while (nombres.empty());
}

void solicitarApellidosEstudiante(string &apellidos, string mensaje) {
    do {
        cout << mensaje;
        getline(cin, apellidos);

        if (apellidos.empty()) {
            cout << "[ERROR] Los apellidos no pueden estar vacíos.\n";
        }
    } while (apellidos.empty());
}

// CRUD de Libros
void registrarLibro() {
    system("cls");

    cout << "\n=== REGISTRO DE NUEVO LIBRO ===\n";
    Libro nuevoLibro;

    do {
        cout << "Ingrese el código del libro: ";
        getline(cin, nuevoLibro.codigo);

        if (nuevoLibro.codigo.empty()) {
            cout << "[ERROR] El código no puede estar vacío.\n";
        } else if (buscarLibro(nuevoLibro.codigo) != -1) {
            cout << "[ERROR] El código del libro ya está registrado (repetido).\n";
        }
    } while (nuevoLibro.codigo.empty() || buscarLibro(nuevoLibro.codigo) != -1);

    do {
        cout << "Ingrese el título: ";
        getline(cin, nuevoLibro.titulo);

        if (nuevoLibro.titulo.empty()) {
            cout << "[ERROR] El título no puede estar vacío.\n";
        }
    } while (nuevoLibro.titulo.empty());

    do {
        cout << "Ingrese el autor: ";
        getline(cin, nuevoLibro.autor);

        if (nuevoLibro.autor.empty()) {
            cout << "[ERROR] El autor no puede estar vacío.\n";
        }
    } while (nuevoLibro.autor.empty());

    do {
        cout << "Ingrese el año de publicación: ";
        cin >> nuevoLibro.anio;
        cin.clear();
        cin.ignore(1000, '\n');

        if (nuevoLibro.anio <= 0 || nuevoLibro.anio > anioActual) {
            cout << "[ERROR] Ingrese un año válido (entre 1 y " << anioActual << ").\n";
        }
    } while (nuevoLibro.anio <= 0 || nuevoLibro.anio > anioActual);

    solicitarCategoriaLibro(nuevoLibro.categoria);

    do {
        cout << "Ingrese la cantidad de ejemplares: ";
        cin >> nuevoLibro.ejemplares;
        cin.clear();
        cin.ignore(1000, '\n');

        if (nuevoLibro.ejemplares <= 0) {
            cout << "[ERROR] La cantidad debe ser mayor a cero.\n";
        }
    } while (nuevoLibro.ejemplares <= 0);

    libros.push_back(nuevoLibro);

    guardarDatos();

    cout << "\n[INFO] ¡Libro registrado exitosamente!\n";

}

void consultarLibros() {
    system("cls");

    if (!libros.empty()) {
        cout << "\n=== CONSULTA DE LIBROS REGISTRADOS ===\n";
        cout << "----------------------------------------\n";
        for (int i = 0; i < libros.size(); ++i) {
            cout << "[Libro #" << (i + 1) << "]\n";
            cout << "Código:     " << libros[i].codigo << "\n";
            cout << "Título:     " << libros[i].titulo << "\n";
            cout << "Autor:      " << libros[i].autor << "\n";
            cout << "Año:        " << libros[i].anio << "\n";
            cout << "Categoría:  " << libros[i].categoria << "\n";
            cout << "Ejemplares: " << libros[i].ejemplares << "\n";
            cout << "----------------------------------------\n";
        }
    } else {
        cout << "\n[INFO] No hay libros registrados.\n";
    }
}

void buscarLibroMenu() {
    system("cls");

    if (libros.empty()) {
        cout << "\n[INFO] No hay libros registrados para buscar.\n";
        return;
    }

    string codigoBusqueda;
    cout << "\n=== BUSCAR LIBRO ===\n";
    cout << "Ingrese el código del libro: ";
    getline(cin, codigoBusqueda);

    int indice = buscarLibro(codigoBusqueda);

    if (indice == -1) {
        cout << "\n[ERROR] No se encontró ningún libro con el código proporcionado.\n";
        return;
    }

    cout << "\n[Libro encontrado]\n";
    cout << "Código:     " << libros[indice].codigo << "\n";
    cout << "Título:     " << libros[indice].titulo << "\n";
    cout << "Autor:      " << libros[indice].autor << "\n";
    cout << "Año:        " << libros[indice].anio << "\n";
    cout << "Categoría:  " << libros[indice].categoria << "\n";
    cout << "Ejemplares: " << libros[indice].ejemplares << "\n";
}

void modificarLibro() {
    system("cls");

    if (libros.empty()) {
        cout << "\n[INFO] No hay libros registrados para modificar.\n";
        return;
    }

    string codigoBusqueda;
    cout << "\n=== MODIFICAR LIBRO ===\n";
    cout << "Ingrese el código del libro a modificar: ";
    getline(cin, codigoBusqueda);

    int indice = buscarLibro(codigoBusqueda);

    if (indice == -1) {
        cout << "\n[ERROR] No se encontró ningún libro con el código proporcionado.\n";
        return;
    }

    cout << "\n[Datos actuales del libro]\n";
    cout << "Código:     " << libros[indice].codigo << "\n";
    cout << "Título:     " << libros[indice].titulo << "\n";
    cout << "Autor:      " << libros[indice].autor << "\n";
    cout << "Año:        " << libros[indice].anio << "\n";
    cout << "Categoría:  " << libros[indice].categoria << "\n";
    cout << "Ejemplares: " << libros[indice].ejemplares << "\n";

    int tipoModificacion = solicitarTipoModificacion();

    if (tipoModificacion == 3) {
        cout << "\n[INFO] Modificación cancelada.\n";
        return;
    }

    Libro libroModificado = libros[indice];

    if (tipoModificacion == 1) {
        cout << "\n--- Ingrese los nuevos datos del libro ---\n";

        do {
            cout << "Nuevo título: ";
            getline(cin, libroModificado.titulo);
            if (libroModificado.titulo.empty()) {
                cout << "[ERROR] El título no puede estar vacío.\n";
            }
        } while (libroModificado.titulo.empty());

        do {
            cout << "Nuevo autor: ";
            getline(cin, libroModificado.autor);
            if (libroModificado.autor.empty()) {
                cout << "[ERROR] El autor no puede estar vacío.\n";
            }
        } while (libroModificado.autor.empty());

        do {
            cout << "Nuevo año de publicación: ";
            cin >> libroModificado.anio;
            cin.clear();
            cin.ignore(1000, '\n');
            if (libroModificado.anio <= 0 || libroModificado.anio > anioActual) {
                cout << "[ERROR] Ingrese un año válido.\n";
            }
        } while (libroModificado.anio <= 0 || libroModificado.anio > anioActual);

        solicitarCategoriaLibro(libroModificado.categoria);
        solicitarTotalEjemplaresLibro(indice, libroModificado);
    } else {
        int datoModificar = 0;

        do {
            cout << "\n¿Qué dato desea modificar?\n";
            cout << "1. Título\n";
            cout << "2. Autor\n";
            cout << "3. Año de publicación\n";
            cout << "4. Categoría\n";
            cout << "5. Ejemplares\n";
            cout << "6. Cancelar\n";
            cout << "Opción: ";
            cin >> datoModificar;

            cin.clear();
            cin.ignore(1000, '\n');

            if (datoModificar < 1 || datoModificar > 6) {
                cout << "[ERROR] Opción no válida.\n";
            }
        } while (datoModificar < 1 || datoModificar > 6);

        if (datoModificar == 6) {
            cout << "\n[INFO] Modificación cancelada.\n";
            return;
        }

        switch (datoModificar) {
            case 1:
                do {
                    cout << "Nuevo título: ";
                    getline(cin, libroModificado.titulo);
                    if (libroModificado.titulo.empty()) {
                        cout << "[ERROR] El título no puede estar vacío.\n";
                    }
                } while (libroModificado.titulo.empty());
                break;
            case 2:
                do {
                    cout << "Nuevo autor: ";
                    getline(cin, libroModificado.autor);
                    if (libroModificado.autor.empty()) {
                        cout << "[ERROR] El autor no puede estar vacío.\n";
                    }
                } while (libroModificado.autor.empty());
                break;
            case 3:
                do {
                    cout << "Nuevo año de publicación: ";
                    cin >> libroModificado.anio;
                    cin.clear();
                    cin.ignore(1000, '\n');
                    if (libroModificado.anio <= 0 || libroModificado.anio > anioActual) {
                        cout << "[ERROR] Ingrese un año válido.\n";
                    }
                } while (libroModificado.anio <= 0 || libroModificado.anio > anioActual);
                break;
            case 4:
                solicitarCategoriaLibro(libroModificado.categoria);
                break;
            case 5:
                solicitarTotalEjemplaresLibro(indice, libroModificado);
                break;
        }
    }

    libros[indice] = libroModificado;

    guardarDatos();

    cout << "\n[INFO] ¡Libro modificado exitosamente!\n";

}

void eliminarLibro() {
    system("cls");

    if (libros.empty()) {
        cout << "\n[INFO] No hay libros registrados para eliminar.\n";
        return;
    }

    string codigoBusqueda;
    cout << "\n=== ELIMINAR LIBRO ===\n";
    cout << "Ingrese el código del libro a eliminar: ";
    getline(cin, codigoBusqueda);

    int indice = buscarLibro(codigoBusqueda);

    if (indice == -1) {
        cout << "\n[ERROR] No se encontró ningún libro con el código proporcionado.\n";
        return;
    } else {
        for (int i = 0; i < prestamos.size(); ++i) {
            if (prestamos[i].codigoLibro == codigoBusqueda) {
                cout << "\n[ERROR] No se puede eliminar el libro porque tiene préstamos activos.\n";
                return;
            }
        }

        libros.erase(libros.begin() + indice);

        guardarDatos();

        cout << "\n[INFO] ¡Libro eliminado exitosamente!\n";
    }

}

// CRUD de Estudiantes
void registrarEstudiante() {
    system("cls");

    cout << "\n=== REGISTRO DE NUEVO ESTUDIANTE ===\n";
    Estudiante nuevoEstudiante;
    bool carnetValido = false;

    solicitarNombresEstudiante(nuevoEstudiante.nombre, "Ingrese los nombres del estudiante: ");
    solicitarApellidosEstudiante(nuevoEstudiante.apellidos, "Ingrese los apellidos del estudiante: ");

    do {
        cout << "Ingrese el carnet del estudiante: ";
        getline(cin, nuevoEstudiante.carnet);

        if (nuevoEstudiante.carnet.empty()) {
            cout << "[ERROR] El carnet no puede estar vacío.\n";
        } else if (buscarEstudiante(nuevoEstudiante.carnet) != -1) {
            cout << "[ERROR] El carnet del estudiante ya está registrado (repetido).\n";
        } else {
            carnetValido = true;
        }
    } while (!carnetValido);

    estudiantes.push_back(nuevoEstudiante);

    guardarDatos();

    cout << "\n[INFO] ¡Estudiante registrado exitosamente!\n";

}

void consultarEstudiantes() {
    system("cls");

    if (!estudiantes.empty()) {
        cout << "\n=== CONSULTA DE ESTUDIANTES REGISTRADOS ===\n";
        cout << "------------------------------------------\n";
        for (int i = 0; i < estudiantes.size(); ++i) {
            cout << "[Estudiante #" << (i + 1) << "]\n";
            cout << "Nombres:    " << estudiantes[i].nombre << "\n";
            cout << "Apellidos:  " << estudiantes[i].apellidos << "\n";
            cout << "Carnet:     " << estudiantes[i].carnet << "\n";
            cout << "------------------------------------------\n";
        }
    } else {
        cout << "\n[INFO] No hay estudiantes registrados.\n";
    }
}

void buscarEstudianteMenu() {
    system("cls");

    if (estudiantes.empty()) {
        cout << "\n[INFO] No hay estudiantes registrados para buscar.\n";
        return;
    }

    string carnetBusqueda;
    cout << "\n=== BUSCAR ESTUDIANTE ===\n";
    cout << "Ingrese el carnet del estudiante: ";
    getline(cin, carnetBusqueda);

    int indice = buscarEstudiante(carnetBusqueda);

    if (indice == -1) {
        cout << "\n[ERROR] No se encontró ningún estudiante con el carnet proporcionado.\n";
        return;
    }

    cout << "\n[Estudiante encontrado]\n";
    cout << "Nombres:    " << estudiantes[indice].nombre << "\n";
    cout << "Apellidos:  " << estudiantes[indice].apellidos << "\n";
    cout << "Carnet:     " << estudiantes[indice].carnet << "\n";
}

void modificarEstudiante() {
    system("cls");

    if (estudiantes.empty()) {
        cout << "\n[INFO] No hay estudiantes registrados para modificar.\n";
        return;
    }

    string carnetBusqueda;
    cout << "\n=== MODIFICAR ESTUDIANTE ===\n";
    cout << "Ingrese el carnet del estudiante a modificar: ";
    getline(cin, carnetBusqueda);

    int indice = buscarEstudiante(carnetBusqueda);

    if (indice == -1) {
        cout << "\n[ERROR] No se encontró ningún estudiante con el carnet proporcionado.\n";
        return;
    }

    cout << "\n[Datos actuales del estudiante]\n";
    cout << "Nombres:    " << estudiantes[indice].nombre << "\n";
    cout << "Apellidos:  " << estudiantes[indice].apellidos << "\n";
    cout << "Carnet:     " << estudiantes[indice].carnet << "\n";

    int tipoModificacion = solicitarTipoModificacion();

    if (tipoModificacion == 3) {
        cout << "\n[INFO] Modificación cancelada.\n";
        return;
    }

    Estudiante estudianteModificado = estudiantes[indice];

    if (tipoModificacion == 1) {
        cout << "\n--- Ingrese los nuevos datos del estudiante ---\n";

        solicitarNombresEstudiante(estudianteModificado.nombre, "Nuevos nombres: ");
        solicitarApellidosEstudiante(estudianteModificado.apellidos, "Nuevos apellidos: ");
    } else {
        int datoModificar = 0;

        do {
            cout << "\n¿Qué dato desea modificar?\n";
            cout << "1. Nombres\n";
            cout << "2. Apellidos\n";
            cout << "3. Cancelar\n";
            cout << "Opción: ";
            cin >> datoModificar;

            cin.clear();
            cin.ignore(1000, '\n');

            if (datoModificar < 1 || datoModificar > 3) {
                cout << "[ERROR] Opción no válida.\n";
            }
        } while (datoModificar < 1 || datoModificar > 3);

        if (datoModificar == 3) {
            cout << "\n[INFO] Modificación cancelada.\n";
            return;
        }

        switch (datoModificar) {
            case 1:
                solicitarNombresEstudiante(estudianteModificado.nombre, "Nuevos nombres: ");
                break;
            case 2:
                solicitarApellidosEstudiante(estudianteModificado.apellidos, "Nuevos apellidos: ");
                break;
        }
    }

    estudiantes[indice] = estudianteModificado;

    guardarDatos();

    cout << "\n[INFO] ¡Estudiante modificado exitosamente!\n";

}

void eliminarEstudiante() {
    system("cls");

    if (estudiantes.empty()) {
        cout << "\n[INFO] No hay estudiantes registrados para eliminar.\n";
        return;
    }

    string carnetBusqueda;
    cout << "\n=== ELIMINAR ESTUDIANTE ===\n";
    cout << "Ingrese el carnet del estudiante a eliminar: ";
    getline(cin, carnetBusqueda);

    int indice = buscarEstudiante(carnetBusqueda);

    if (indice == -1) {
        cout << "\n[ERROR] No se encontró ningún estudiante con el carnet proporcionado.\n";
        return;
    } else {
        for (int i = 0; i < prestamos.size(); ++i) {
            if (prestamos[i].carnet == carnetBusqueda) {
                cout << "\n[ERROR] No se puede eliminar el estudiante porque tiene préstamos activos.\n";
                return;
            }
        }

        estudiantes.erase(estudiantes.begin() + indice);

        guardarDatos();

        cout << "\n[INFO] ¡Estudiante eliminado exitosamente!\n";
    }

}

// Funciones relacionadas a préstamos, devoluciones y stock
void realizarPrestamo() {
    system("cls");

    if (estudiantes.empty() || libros.empty()) {
        cout << "\n[INFO] No hay estudiantes o libros para realizar el préstamo.\n";
        return;
    }

    cout << "\n=== REGISTRAR PRÉSTAMO ===\n";
    string carnetBusqueda, codigoBusqueda;

    do {
        cout << "Ingrese el carnet del estudiante: ";
        getline(cin, carnetBusqueda);

        if (carnetBusqueda.empty()) {
            cout << "[ERROR] El carnet no puede estar vacío.\n";
        }
    } while (carnetBusqueda.empty());

    do {
        cout << "Ingrese el código del libro: ";
        getline(cin, codigoBusqueda);

        if (codigoBusqueda.empty()) {
            cout << "[ERROR] El código no puede estar vacío.\n";
        }
    } while (codigoBusqueda.empty());

    int indiceEstudiante = buscarEstudiante(carnetBusqueda);
    int indiceLibro = buscarLibro(codigoBusqueda);

    if (indiceEstudiante == -1 || indiceLibro == -1) {
        cout << "\n[ERROR] No se encontró al estudiante o al libro con los datos proporcionados.\n";
        return;
    }

    if (libros[indiceLibro].ejemplares <= 0) {
        cout << "\n[ERROR] No hay ejemplares disponibles de '" << libros[indiceLibro].titulo << "'.\n";
        return;
    }

    if (buscarPrestamo(carnetBusqueda, codigoBusqueda) != -1) {
        cout << "\n[ERROR] El estudiante ya tiene un préstamo activo de este libro.\n";
        return;
    }

    Prestamo nuevoPrestamo;
    nuevoPrestamo.carnet = carnetBusqueda;
    nuevoPrestamo.codigoLibro = codigoBusqueda;
    prestamos.push_back(nuevoPrestamo);

    // Restamos un ejemplar disponible al prestar el libro
    libros[indiceLibro].ejemplares--;

    guardarDatos();

    cout << "\n[INFO] ¡Préstamo registrado exitosamente!\n";
    cout << "-----------------------------------------\n";
    cout << "Estudiante: \n";
    cout << "Nombres:   " << estudiantes[indiceEstudiante].nombre << "\n";
    cout << "Apellidos: " << estudiantes[indiceEstudiante].apellidos << "\n";
    cout << "Carnet:    " << estudiantes[indiceEstudiante].carnet;
    cout << "\n-----------------------------------------\n";
    cout << "Libro: \n";
    cout << "Título:     " << libros[indiceLibro].titulo << "\n";
    cout << "Código:     " << libros[indiceLibro].codigo << "\n";
    cout << "Autor:      " << libros[indiceLibro].autor << "\n";
    cout << "Año:        " << libros[indiceLibro].anio << "\n";
    cout << "Categoría:  " << libros[indiceLibro].categoria << "\n";
    cout << "Ejemplares disponibles: " << libros[indiceLibro].ejemplares;
    cout << "\n-----------------------------------------\n";

}

void realizarDevolucion() {
    system("cls");

    if (prestamos.empty()) {
        cout << "\n[INFO] No hay préstamos activos para devolver.\n";
        return;
    }

    cout << "\n=== REGISTRO DE DEVOLUCIÓN ===\n";
    string carnetBusqueda, codigoBusqueda;

    do {
        cout << "Ingrese el carnet del estudiante: ";
        getline(cin, carnetBusqueda);

        if (carnetBusqueda.empty()) {
            cout << "[ERROR] El carnet no puede estar vacío.\n";
        }
    } while (carnetBusqueda.empty());

    do {
        cout << "Ingrese el código del libro a devolver: ";
        getline(cin, codigoBusqueda);

        if (codigoBusqueda.empty()) {
            cout << "[ERROR] El código no puede estar vacío.\n";
        }
    } while (codigoBusqueda.empty());

    int indicePrestamo = buscarPrestamo(carnetBusqueda, codigoBusqueda);

    if (indicePrestamo == -1) {
        cout << "\n[ERROR] No existe un préstamo activo con el carnet y código proporcionados.\n";
        return;
    }

    int indiceEstudiante = buscarEstudiante(carnetBusqueda);
    int indiceLibro = buscarLibro(codigoBusqueda);

    Devolucion nuevaDevolucion;
    nuevaDevolucion.carnet = carnetBusqueda;
    nuevaDevolucion.codigoLibro = codigoBusqueda;
    devoluciones.push_back(nuevaDevolucion);

    prestamos.erase(prestamos.begin() + indicePrestamo);

    cout << "\n[INFO] ¡Devolución registrada exitosamente!\n";
    if (indiceEstudiante != -1) {
        cout << "Estudiante: " << estudiantes[indiceEstudiante].nombre << " " << estudiantes[indiceEstudiante].apellidos << "\n";
    }
    if (indiceLibro != -1) {
        // Sumamos el ejemplar devuelto al stock disponible
        libros[indiceLibro].ejemplares++;
        cout << "Libro:      " << libros[indiceLibro].titulo << " (Código: " << libros[indiceLibro].codigo << ")\n";
        cout << "Ejemplares actuales disponibles: " << libros[indiceLibro].ejemplares << "\n";
    }

    guardarDatos();
}

void consultarPrestamosYDevoluciones() {
    system("cls");

    cout << "\n=== PRÉSTAMOS ACTIVOS ===\n";

    if (prestamos.empty()) {
        cout << "[INFO] No hay préstamos activos.\n";
    } else {
        cout << "----------------------------------------\n";
        for (int i = 0; i < prestamos.size(); ++i) {
            int indiceEstudiante = buscarEstudiante(prestamos[i].carnet);
            int indiceLibro = buscarLibro(prestamos[i].codigoLibro);

            cout << "[Préstamo #" << (i + 1) << "]\n";
            cout << "Carnet:     " << prestamos[i].carnet << "\n";
            if (indiceEstudiante != -1) {
                cout << "Estudiante: " << estudiantes[indiceEstudiante].nombre << " " << estudiantes[indiceEstudiante].apellidos << "\n";
            }
            cout << "Código:     " << prestamos[i].codigoLibro << "\n";
            if (indiceLibro != -1) {
                cout << "Libro:      " << libros[indiceLibro].titulo << "\n";
            }
            cout << "----------------------------------------\n";
        }
    }

    cout << "\n=== DEVOLUCIONES REGISTRADAS ===\n";

    if (devoluciones.empty()) {
        cout << "[INFO] No hay devoluciones registradas.\n";
    } else {
        cout << "----------------------------------------\n";
        for (int i = 0; i < devoluciones.size(); ++i) {
            int indiceEstudiante = buscarEstudiante(devoluciones[i].carnet);
            int indiceLibro = buscarLibro(devoluciones[i].codigoLibro);

            cout << "[Devolución #" << (i + 1) << "]\n";
            cout << "Carnet:     " << devoluciones[i].carnet << "\n";
            if (indiceEstudiante != -1) {
                cout << "Estudiante: " << estudiantes[indiceEstudiante].nombre << " " << estudiantes[indiceEstudiante].apellidos << "\n";
            }
            cout << "Código:     " << devoluciones[i].codigoLibro << "\n";
            if (indiceLibro != -1) {
                cout << "Libro:      " << libros[indiceLibro].titulo << "\n";
            }
            cout << "----------------------------------------\n";
        }
    }
}

void agregarStock() {
    system("cls");

    if (libros.empty()) {
        cout << "\n[INFO] No hay libros registrados para gestionar stock.\n";
        return;
    }

    string codigoBusqueda;
    cout << "\n=== AGREGAR STOCK A UN LIBRO ===\n";
    cout << "Ingrese el código del libro: ";
    getline(cin, codigoBusqueda);

    int indice = buscarLibro(codigoBusqueda);

    if (indice == -1) {
        cout << "\n[ERROR] No se encontró ningún libro con el código proporcionado.\n";
        return;
    } else {
        int nuevosEjemplares = 0;
        cout << "\nLibro encontrado: " << libros[indice].titulo << "\n";
        cout << "Stock actual: " << libros[indice].ejemplares << " ejemplares.\n";

        do {
            cout << "\nIngrese la cantidad de libros nuevos a agregar al stock: ";
            cin >> nuevosEjemplares;
            cin.clear();
            cin.ignore(1000, '\n');

            if (nuevosEjemplares <= 0) {
                cout << "[ERROR] La cantidad a agregar debe ser mayor a cero.\n";
            }
        } while (nuevosEjemplares <= 0);

        libros[indice].ejemplares += nuevosEjemplares;

        guardarDatos();

        cout << "\n[INFO] ¡Stock actualizado exitosamente!\n";
        cout << "El nuevo stock de '" << libros[indice].titulo << "' es de " << libros[indice].ejemplares << " ejemplares.\n";
    }

}

// Reportes del sistema
void reporteLibrosSinExistencias() {
    system("cls");

    cout << "\n=== LIBROS CON 0 EXISTENCIAS ===\n";

    int cantidad = 0;

    for (int i = 0; i < libros.size(); ++i) {
        if (libros[i].ejemplares == 0) {
            if (cantidad == 0) {
                cout << "----------------------------------------\n";
            }

            cantidad++;
            cout << "[Libro #" << cantidad << "]\n";
            cout << "Código:     " << libros[i].codigo << "\n";
            cout << "Título:     " << libros[i].titulo << "\n";
            cout << "Autor:      " << libros[i].autor << "\n";
            cout << "Categoría:  " << libros[i].categoria << "\n";
            cout << "Año:        " << libros[i].anio << "\n";
            cout << "----------------------------------------\n";
        }
    }

    if (cantidad == 0) {
        cout << "[INFO] No hay libros con 0 existencias disponibles.\n";
    } else {
        cout << "Total de libros sin existencias: " << cantidad << "\n";
    }
}

void reporteLibrosMasPrestados() {
    system("cls");

    cout << "\n=== LIBROS MÁS PRESTADOS ===\n";

    struct ConteoLibro {
        string codigo;
        string titulo;
        int veces;
    };

    vector<ConteoLibro> conteos;

    for (int i = 0; i < libros.size(); ++i) {
        int veces = 0;

        for (int j = 0; j < prestamos.size(); ++j) {
            if (prestamos[j].codigoLibro == libros[i].codigo) {
                veces++;
            }
        }

        for (int j = 0; j < devoluciones.size(); ++j) {
            if (devoluciones[j].codigoLibro == libros[i].codigo) {
                veces++;
            }
        }

        if (veces > 0) {
            ConteoLibro conteo;
            conteo.codigo = libros[i].codigo;
            conteo.titulo = libros[i].titulo;
            conteo.veces = veces;
            conteos.push_back(conteo);
        }
    }

    if (conteos.empty()) {
        cout << "[INFO] No hay préstamos registrados todavía.\n";
        return;
    }

    // Ordenamiento descendente por cantidad de préstamos
    for (int i = 0; i < conteos.size() - 1; ++i) {
        for (int j = 0; j < conteos.size() - 1 - i; ++j) {
            if (conteos[j].veces < conteos[j + 1].veces) {
                ConteoLibro temporal = conteos[j];
                conteos[j] = conteos[j + 1];
                conteos[j + 1] = temporal;
            }
        }
    }

    cout << "----------------------------------------\n";
    for (int i = 0; i < conteos.size(); ++i) {
        cout << (i + 1) << ". " << conteos[i].titulo << "\n";
        cout << "   Código: " << conteos[i].codigo
             << " | Veces prestado: " << conteos[i].veces << "\n";
    }
    cout << "----------------------------------------\n";
}

void reporteLibrosPorCategoria() {
    system("cls");

    cout << "\n=== CANTIDAD DE LIBROS POR CATEGORÍA ===\n";

    if (libros.empty()) {
        cout << "[INFO] No hay libros registrados.\n";
        return;
    }

    vector<string> categorias;
    vector<int> cantidades;
    vector<int> ejemplaresDisponibles;

    for (int i = 0; i < libros.size(); ++i) {
        int posicion = -1;

        for (int j = 0; j < categorias.size(); ++j) {
            if (categorias[j] == libros[i].categoria) {
                posicion = j;
                break;
            }
        }

        if (posicion == -1) {
            categorias.push_back(libros[i].categoria);
            cantidades.push_back(1);
            ejemplaresDisponibles.push_back(libros[i].ejemplares);
        } else {
            cantidades[posicion]++;
            ejemplaresDisponibles[posicion] += libros[i].ejemplares;
        }
    }

    cout << "----------------------------------------\n";
    for (int i = 0; i < categorias.size(); ++i) {
        cout << categorias[i] << ":\n";
        cout << "  Libros registrados:     " << cantidades[i] << "\n";
        cout << "  Ejemplares disponibles: " << ejemplaresDisponibles[i] << "\n";
        cout << "----------------------------------------\n";
    }

    cout << "Total de libros registrados: " << libros.size() << "\n";
}

void reporteCantidadEstudiantes() {
    system("cls");

    cout << "\n=== CANTIDAD DE ESTUDIANTES REGISTRADOS ===\n";
    cout << "----------------------------------------\n";
    cout << "Total de estudiantes en el sistema: " << estudiantes.size() << "\n";
    cout << "----------------------------------------\n";
}

void reporteUsuariosConPrestamosActivos() {
    system("cls");

    cout << "\n=== USUARIOS CON PRÉSTAMOS ACTIVOS ===\n";

    vector<string> carnets;

    for (int i = 0; i < prestamos.size(); ++i) {
        bool yaRegistrado = false;

        for (int j = 0; j < carnets.size(); ++j) {
            if (carnets[j] == prestamos[i].carnet) {
                yaRegistrado = true;
                break;
            }
        }

        if (!yaRegistrado) {
            carnets.push_back(prestamos[i].carnet);
        }
    }

    cout << "----------------------------------------\n";
    cout << "Cantidad de usuarios con préstamos activos: " << carnets.size() << "\n";
    cout << "----------------------------------------\n";

    if (!carnets.empty()) {
        cout << "Detalle:\n";
        for (int i = 0; i < carnets.size(); ++i) {
            int indice = buscarEstudiante(carnets[i]);

            cout << "- Carnet: " << carnets[i];
            if (indice != -1) {
                cout << " | " << estudiantes[indice].nombre << " " << estudiantes[indice].apellidos;
            }
            cout << "\n";
        }
        cout << "----------------------------------------\n";
    }
}

// Persistencia: un registro por línea, campos separados por '|'
void cargarDatos() {
    ifstream archivoLibros("libros.txt");

    if (archivoLibros.is_open()) {
        string linea;

        while (getline(archivoLibros, linea)) {
            if (linea.empty()) {
                continue;
            }

            stringstream ss(linea);
            Libro libro;
            string anioTexto, ejemplaresTexto;

            getline(ss, libro.codigo, '|');
            getline(ss, libro.titulo, '|');
            getline(ss, libro.autor, '|');
            getline(ss, libro.categoria, '|');
            getline(ss, anioTexto, '|');
            getline(ss, ejemplaresTexto);

            if (libro.codigo.empty() || libro.titulo.empty() || libro.autor.empty() ||
                libro.categoria.empty() || anioTexto.empty() || ejemplaresTexto.empty()) {
                continue;
            }

            libro.anio = atoi(anioTexto.c_str());
            libro.ejemplares = atoi(ejemplaresTexto.c_str());

            if (libro.anio <= 0 || libro.anio > anioActual || libro.ejemplares < 0) {
                continue;
            }

            libros.push_back(libro);
        }

        archivoLibros.close();
    }

    ifstream archivoEstudiantes("estudiantes.txt");

    if (archivoEstudiantes.is_open()) {
        string linea;

        while (getline(archivoEstudiantes, linea)) {
            if (linea.empty()) {
                continue;
            }

            stringstream ss(linea);
            Estudiante estudiante;

            getline(ss, estudiante.nombre, '|');
            getline(ss, estudiante.apellidos, '|');
            getline(ss, estudiante.carnet);

            if (estudiante.nombre.empty() || estudiante.apellidos.empty() || estudiante.carnet.empty()) {
                continue;
            }

            estudiantes.push_back(estudiante);
        }

        archivoEstudiantes.close();
    }

    ifstream archivoPrestamos("prestamos.txt");

    if (archivoPrestamos.is_open()) {
        string linea;

        while (getline(archivoPrestamos, linea)) {
            if (linea.empty()) {
                continue;
            }

            stringstream ss(linea);
            Prestamo prestamo;

            getline(ss, prestamo.carnet, '|');
            getline(ss, prestamo.codigoLibro);

            if (prestamo.carnet.empty() || prestamo.codigoLibro.empty()) {
                continue;
            }

            // Solo se cargan préstamos cuyos datos sigan existiendo
            if (buscarEstudiante(prestamo.carnet) == -1 || buscarLibro(prestamo.codigoLibro) == -1) {
                continue;
            }

            prestamos.push_back(prestamo);
        }

        archivoPrestamos.close();
    }

    ifstream archivoDevoluciones("devoluciones.txt");

    if (archivoDevoluciones.is_open()) {
        string linea;

        while (getline(archivoDevoluciones, linea)) {
            if (linea.empty()) {
                continue;
            }

            stringstream ss(linea);
            Devolucion devolucion;

            getline(ss, devolucion.carnet, '|');
            getline(ss, devolucion.codigoLibro);

            if (devolucion.carnet.empty() || devolucion.codigoLibro.empty()) {
                continue;
            }

            devoluciones.push_back(devolucion);
        }

        archivoDevoluciones.close();
    }
}

void guardarDatos() {
    ofstream archivoLibros("libros.txt");

    if (!archivoLibros.is_open()) {
        cout << "\n[ERROR] No se pudo abrir libros.txt para guardar.\n";
    } else {
        for (int i = 0; i < libros.size(); ++i) {
            archivoLibros << libros[i].codigo << "|"
                          << libros[i].titulo << "|"
                          << libros[i].autor << "|"
                          << libros[i].categoria << "|"
                          << libros[i].anio << "|"
                          << libros[i].ejemplares << "\n";
        }

        archivoLibros.close();
    }

    ofstream archivoEstudiantes("estudiantes.txt");

    if (!archivoEstudiantes.is_open()) {
        cout << "\n[ERROR] No se pudo abrir estudiantes.txt para guardar.\n";
    } else {
        for (int i = 0; i < estudiantes.size(); ++i) {
            archivoEstudiantes << estudiantes[i].nombre << "|"
                               << estudiantes[i].apellidos << "|"
                               << estudiantes[i].carnet << "\n";
        }

        archivoEstudiantes.close();
    }

    ofstream archivoPrestamos("prestamos.txt");

    if (!archivoPrestamos.is_open()) {
        cout << "\n[ERROR] No se pudo abrir prestamos.txt para guardar.\n";
    } else {
        for (int i = 0; i < prestamos.size(); ++i) {
            archivoPrestamos << prestamos[i].carnet << "|"
                             << prestamos[i].codigoLibro << "\n";
        }

        archivoPrestamos.close();
    }

    ofstream archivoDevoluciones("devoluciones.txt");

    if (!archivoDevoluciones.is_open()) {
        cout << "\n[ERROR] No se pudo abrir devoluciones.txt para guardar.\n";
    } else {
        for (int i = 0; i < devoluciones.size(); ++i) {
            archivoDevoluciones << devoluciones[i].carnet << "|"
                                << devoluciones[i].codigoLibro << "\n";
        }

        archivoDevoluciones.close();
    }
}
