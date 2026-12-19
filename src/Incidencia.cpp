#include "Incidencia.h"

#include <stdexcept>

#include "Equipo.h"

int Incidencia::siguienteId = 1;

// ----- HU-12 · Jesús -----
void Incidencia::cerrar() {
    // PENDIENTE (HU-12)
    // 1. Si ya está cerrada, lanzar std::runtime_error
    // 2. Cambiar el estado a CERRADA
    // 3. Llamar a equipo.desbloquear()
    throw std::logic_error("HU-12 pendiente: cerrar()");
}
