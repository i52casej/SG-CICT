#ifndef EQUIPO_H
#define EQUIPO_H

#include <memory>
#include <string>
#include <vector>

#include "Tipos.h"

class Reserva;
class Incidencia;

// Equipo analítico del CICT que se reserva por franjas horarias
class Equipo {
public:
    Equipo(int id, const std::string& nombre, const std::string& tipo, const std::string& laboratorio,
           const std::string& edificio, EstadoEquipo estado, bool requiereSupervision);
    ~Equipo();
    Equipo(const Equipo&) = delete;
    Equipo& operator=(const Equipo&) = delete;

    static const std::vector<Equipo*>& listarEquipos();

    int getId() const { return id; }
    std::string getNombre() const { return nombre; }
    std::string getTipo() const { return tipo; }
    std::string getLaboratorio() const { return laboratorio; }
    std::string getEdificio() const { return edificio; }
    EstadoEquipo getEstado() const { return estado; }
    bool getRequiereSupervision() const { return requiereSupervision; }
    const std::vector<std::shared_ptr<Reserva>>& getReservas() const { return reservas; }
    const std::vector<std::shared_ptr<Incidencia>>& getIncidencias() const { return incidencias; }

    void agregarReserva(const std::shared_ptr<Reserva>& reserva) { reservas.push_back(reserva); }
    void agregarIncidencia(const std::shared_ptr<Incidencia>& incidencia) { incidencias.push_back(incidencia); }
    void cambiarEstado(EstadoEquipo nuevoEstado) { estado = nuevoEstado; }

    bool estaDisponible(const Date& fecha, const Time& horaInicio, const Time& horaFin) const; // HU-05
    bool tieneIncidenciaAbierta() const;                                                       // HU-11
    void bloquear();                                                                           // HU-12
    void desbloquear();                                                                        // HU-12

private:
    int id;
    std::string nombre;
    std::string tipo;
    std::string laboratorio;
    std::string edificio;
    EstadoEquipo estado;
    bool requiereSupervision;
    std::vector<std::shared_ptr<Reserva>> reservas;
    std::vector<std::shared_ptr<Incidencia>> incidencias;

    static std::vector<Equipo*> equipos; // todos los equipos que existen
};

#endif
