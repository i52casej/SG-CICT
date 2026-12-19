#ifndef INCIDENCIA_H
#define INCIDENCIA_H

#include <string>

#include "Tipos.h"

class Equipo;
class Usuario;

// Parte de avería de un equipo
class Incidencia {
public:
    // Una incidencia nueva está siempre ABIERTA
    Incidencia(Equipo& equipo, Usuario& autor, const std::string& descripcion, const Date& fecha)
        : id(siguienteId++), equipo(equipo), autor(autor), descripcion(descripcion), fecha(fecha),
          estado(EstadoIncidencia::ABIERTA) {}

    int getId() const { return id; }
    void setId(int nuevoId) { // solo para cargar incidencias guardadas
        id = nuevoId;
        if (id >= siguienteId) siguienteId = id + 1;
    }
    Equipo& getEquipo() const { return equipo; }
    Usuario& getAutor() const { return autor; }
    std::string getDescripcion() const { return descripcion; }
    Date getFecha() const { return fecha; }
    EstadoIncidencia getEstado() const { return estado; }
    void setEstado(EstadoIncidencia nuevoEstado) { estado = nuevoEstado; }

    bool estaAbierta() const { return estado == EstadoIncidencia::ABIERTA; }
    void cerrar(); // HU-12

private:
    int id;
    Equipo& equipo;
    Usuario& autor;
    std::string descripcion;
    Date fecha;
    EstadoIncidencia estado;

    static int siguienteId;
};

#endif
