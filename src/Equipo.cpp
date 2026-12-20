#include "Equipo.h"

#include <algorithm>
#include <stdexcept>

#include "Incidencia.h"
#include "Reserva.h"

std::vector<Equipo*> Equipo::equipos;

Equipo::Equipo(int id, const std::string& nombre, const std::string& tipo, const std::string& laboratorio,
               const std::string& edificio, EstadoEquipo estado, bool requiereSupervision)
    : id(id), nombre(nombre), tipo(tipo), laboratorio(laboratorio), edificio(edificio), estado(estado),
      requiereSupervision(requiereSupervision) {
    equipos.push_back(this);
}

Equipo::~Equipo() { equipos.erase(std::remove(equipos.begin(), equipos.end(), this), equipos.end()); }

const std::vector<Equipo*>& Equipo::listarEquipos() { return equipos; }

// ----- HU-05 · David -----
bool Equipo::estaDisponible(const Date& fecha, const Time& horaInicio, const Time& horaFin) const {
    if (estado != EstadoEquipo::DISPONIBLE) return false;

    for (const auto& reserva : reservas) {
        if (reserva->getEstado() == EstadoReserva::CONFIRMADA && reserva->getFecha() == fecha &&
            reserva->seSolapaCon(horaInicio, horaFin))
            return false;
    }
    return true;
}

// ----- HU-11 y HU-12 · Jesús -----
bool Equipo::tieneIncidenciaAbierta() const {
    for (const auto& incidencia : incidencias)
        if (incidencia->estaAbierta()) return true;
    return false;
}

void Equipo::bloquear() {
    // 1. El equipo deja de poder reservarse
    estado = EstadoEquipo::AVERIADO;

    // 2. Cancelar las reservas confirmadas de hoy en adelante (las pasadas ya se usaron)
    const Date hoy = Date::hoy();
    for (const auto& reserva : reservas)
        if (reserva->getEstado() == EstadoReserva::CONFIRMADA && !(reserva->getFecha() < hoy))
            reserva->cancelar("el equipo está averiado y queda bloqueado hasta que se repare");
}

void Equipo::desbloquear() { estado = EstadoEquipo::DISPONIBLE; }
