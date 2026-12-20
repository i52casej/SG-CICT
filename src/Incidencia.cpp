#include "Incidencia.h"

#include <stdexcept>

#include "Equipo.h"

int Incidencia::siguienteId = 1;

// ----- HU-12 · Jesús -----
void Incidencia::cerrar() {
    if (!estaAbierta()) throw std::runtime_error("La incidencia " + std::to_string(id) + " ya está cerrada");
    estado = EstadoIncidencia::CERRADA;
    equipo.desbloquear(); // el equipo vuelve a estar DISPONIBLE
}
