#include "RecomendacionGuardada.h" // Incluye tu clase

void guardarRecomendacion(int idUsuario, const Track& track) {
    RecomendacionGuardada rec;
    rec.Cargar(idUsuario, track); // Pide datos y asigna
    rec.setEstado(true); // Activo
    if (rec.escribirEnDisco())
        std::cout << "Recomendación guardada correctamente.\n";
    else
        std::cout << "Error al guardar la recomendación.\n";
}
