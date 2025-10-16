#pragma once
#include "Fecha.h"      // Incluye tu clase Fecha
#include "Track.h"      // Incluye tu clase Track
#include <cstring>
#include <iostream>

class RecomendacionGuardada {
private:
    int idUsuario;
    char tema[50];
    char artista[50];
    char album[50];
    Fecha fechaGuardado;
    bool estado; // true = activa, false = borrada

public:
    // Constructor por defecto
    RecomendacionGuardada() : idUsuario(0), estado(true) {
        tema[0] = artista[0] = album[0] = '\0';
    }

    // Cargar datos desde Track y usuario
    void Cargar(int userID, const Track& guardada) {
        idUsuario = userID;
        strncpy(tema, guardada.getName().c_str(), 49);
        tema[49] = '\0';
        strncpy(artista, guardada.getArtistsString().c_str(), 49);
        artista[49] = '\0';
        strncpy(album, guardada.getAlbum().c_str(), 49);
        album[49] = '\0';
        // Aquí puedes pedir la fecha o asignar la actual
        // Ejemplo: fechaGuardado.Cargar(d, m, a, h, mn);
        estado = true;
    }

    void Mostrar() const {
        std::cout << "Tema: " << tema << "\nArtista: " << artista << "\nAlbum: " << album << "\n";
        std::cout << "Fecha guardado: "; fechaGuardado.Mostrar();
        std::cout << (estado ? " [Activo]\n" : " [Borrado]\n");
    }

    bool leerDeDisco(int pos) {
        FILE* p = fopen("recomendaciones.dat", "rb");
        if (!p) return false;
        fseek(p, pos * sizeof(RecomendacionGuardada), SEEK_SET);
        bool ok = fread(this, sizeof(RecomendacionGuardada), 1, p);
        fclose(p);
        return ok;
    }

    bool escribirEnDisco() {
        FILE* p = fopen("recomendaciones.dat", "ab");
        if (!p) return false;
        bool ok = fwrite(this, sizeof(RecomendacionGuardada), 1, p);
        fclose(p);
        return ok;
    }

    // Getters y setters
    bool getEstado() const { return estado; }
    void setEstado(bool e) { estado = e; }
    int getIdUsuario() const { return idUsuario; }
    const char* getTema() const { return tema; }
    const char* getArtista() const { return artista; }
    const char* getAlbum() const { return album; }
};
