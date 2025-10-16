#include "Usuarios.h"
#include <iostream>
#include <cstring>
#include <fstream>

void Usuario::Cargar() {
    std::cout << "Ingrese nombre de usuario: ";
    std::cin.getline(nombre, 30);
    std::cout << "Ingrese hasta 5 géneros preferidos:\n";
    for (int i = 0; i < 5; i++) {
        std::cout << "Género " << (i+1) << ": ";
        std::cin.getline(generosPreferidos[i], 30);
    }
    estado = true;
}

void Usuario::Mostrar() {
    std::cout << "Usuario: " << nombre << "\nGéneros: ";
    for (int i = 0; i < 5; i++) {
        std::cout << generosPreferidos[i];
        if (i < 4) std::cout << ", ";
    }
    std::cout << "\n";
}

bool Usuario::escribirEnDisco() {
    std::ofstream archivo("usuarios.dat", std::ios::app | std::ios::binary);
    if (!archivo) return false;
    archivo.write((char*)this, sizeof(Usuario));
    archivo.close();
    return true;
}

bool Usuario::leerDeDisco(int pos) {
    std::ifstream archivo("usuarios.dat", std::ios::binary);
    if (!archivo) return false;
    archivo.seekg(pos * sizeof(Usuario));
    archivo.read((char*)this, sizeof(Usuario));
    bool ok = archivo.good();
    archivo.close();
    return ok;
}
