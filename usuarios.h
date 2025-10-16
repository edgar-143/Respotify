#include <cstring>

class Usuario {
private:
    int idUsuario;
    char nombre[30];
    char generosPreferidos[5][30];
    bool estado;
public:
    void Cargar();
    void Mostrar();
    bool leerDeDisco(int pos);
    bool escribirEnDisco();
    const char* getNombre() const { return nombre; }
    void setNombre(const char* n) { strncpy(nombre, n, 29); }
};
