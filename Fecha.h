#pragma once

class Fecha {
private:
    int dia, mes, anio;
    int hora, min;
public:
    Fecha();
    void Cargar(int d, int m, int a, int h, int mn);
    void Mostrar() const;
    // Getters y setters si los necesitas
    int getDia() const { return dia; }
    int getMes() const { return mes; }
    int getAnio() const { return anio; }
    int getHora() const { return hora; }
    int getMin() const { return min; }
};
