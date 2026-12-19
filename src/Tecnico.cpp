#include "Tecnico.h"

#include <stdexcept>

#include "Equipo.h"
#include "Incidencia.h"

// ----- HU-12 · Jesús -----
void Tecnico::cerrarIncidencia(Incidencia& /*incidencia*/) {
    // PENDIENTE (HU-12): llamar a incidencia.cerrar()
    throw std::logic_error("HU-12 pendiente: cerrarIncidencia()");
}

// ----- HU-09 · Jesús -----
void Tecnico::cambiarEstadoEquipo(Equipo& /*equipo*/, EstadoEquipo /*nuevoEstado*/) {
    // PENDIENTE (HU-09)
    // 1. Si el equipo tiene una incidencia abierta y el nuevo estado es DISPONIBLE,
    //    lanzar std::runtime_error: antes hay que cerrar la incidencia
    // 2. Llamar a equipo.cambiarEstado()
    throw std::logic_error("HU-09 pendiente: cambiarEstadoEquipo()");
}
