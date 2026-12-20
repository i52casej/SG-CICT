#include "Tecnico.h"

#include <stdexcept>

#include "Equipo.h"
#include "Incidencia.h"

// ----- HU-12 · Jesús -----
void Tecnico::cerrarIncidencia(Incidencia& incidencia) { incidencia.cerrar(); }

// ----- HU-09 · Jesús -----
void Tecnico::cambiarEstadoEquipo(Equipo& equipo, EstadoEquipo nuevoEstado) {
    // CU11, flujo 2a: un equipo con una incidencia abierta no vuelve a estar disponible
    if (nuevoEstado == EstadoEquipo::DISPONIBLE && equipo.tieneIncidenciaAbierta())
        throw std::runtime_error(equipo.getNombre() +
                                 " tiene una incidencia abierta: antes hay que cerrarla (opción 8)");
    equipo.cambiarEstado(nuevoEstado);
}
