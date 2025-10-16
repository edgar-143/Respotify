#include <iostream>
#include <string>
#include "Usuarios.h"
#include "Fecha.h"
#include "Track.h"
#include "recomendacionGuardada.h"
#include "Utilities.h"
#include "CurlHandler.h"
#include "SpotifyClient.h"
#include "SearchInterface.h"
#include "json.hpp"

using namespace std;

void registrarUsuario() {
    Usuario u;
    u.Cargar();
    if (u.escribirEnDisco())
        std::cout << "Usuario registrado correctamente.\n";
    else
        std::cout << "Error al registrar usuario.\n";
}

void mostrarUsuarios() {
    Usuario u;
    int pos = 0;
    std::cout << "Lista de usuarios:\n";
    while (u.leerDeDisco(pos)) {
        std::cout << pos << ") ";
        u.Mostrar();
        pos++;
    }
}

int seleccionarUsuario() {
    mostrarUsuarios();
    std::cout << "Ingrese el número de usuario para iniciar sesión: ";
    int seleccion;
    std::cin >> seleccion;
    std::cin.ignore();
    return seleccion;
}

void menuPrincipal() {
    int opcion;
    do {
        std::cout << "\n1) Registrar usuario\n2) Seleccionar usuario y buscar música\n3) Salir\nOpción: ";
        std::cin >> opcion;
        std::cin.ignore();
        switch (opcion) {
            case 1:
                registrarUsuario();
                break;
            case 2: {
                int userPos = seleccionarUsuario();
                std::cout << "Usuario seleccionado: " << userPos << "\n";
                // Aquí puedes cargar el usuario si lo necesitas
                // Iniciar búsqueda en Spotify
                std::string client_id = "4961a9a159f6473796342d74a2ca66c4";
                std::string client_secret = "dd94b8b18bc54e2380623bb3f27f8145";
                SearchInterface app(client_id, client_secret);
                app.run();
                break;
            }
        }
    } while (opcion != 3);
}

int main() {
    menuPrincipal();
    return 0;
}



