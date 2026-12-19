#ifndef TECNICO_H
#define TECNICO_H

#include "Usuario.h"

// Técnico de laboratorio: mantiene los equipos y gestiona las incidencias
class Tecnico : public Usuario {
public:
    Tecnico(int id, const std::string& nombre, const std::string& correo, EstadoCuenta estadoCuenta)
        : Usuario(id, nombre, correo, estadoCuenta) {}

    std::string getRol() const override { return "TECNICO"; }

    void cerrarIncidencia(Incidencia& incidencia);                       // HU-12
    void cambiarEstadoEquipo(Equipo& equipo, EstadoEquipo nuevoEstado);  // HU-09
};

#endif
