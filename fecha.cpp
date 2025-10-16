#include "Fecha.h"
#include <iostream>

Fecha::Fecha() : dia(1), mes(1), anio(2000), hora(0), min(0) {}

void Fecha::Cargar(int d, int m, int a, int h, int mn) {
    dia = d;
    mes = m;
    anio = a;
    hora = h;
    min = mn;
}

void Fecha::Mostrar() const {
    std::cout << dia << "/" << mes << "/" << anio << " " << hora << ":" << (min < 10 ? "0" : "") << min;
}
