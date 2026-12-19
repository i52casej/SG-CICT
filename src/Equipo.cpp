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
    // PENDIENTE (HU-11)
    // Devolver true si alguna incidencia del equipo está abierta
    throw std::logic_error("HU-11 pendiente: tieneIncidenciaAbierta()");
}

void Equipo::bloquear() {
    // PENDIENTE (HU-12)
    // 1. Poner el equipo en estado AVERIADO
    // 2. Cancelar cada reserva CONFIRMADA cuya fecha sea hoy o posterior (Date::hoy())
    throw std::logic_error("HU-12 pendiente: bloquear()");
}

void Equipo::desbloquear() {
    // PENDIENTE (HU-12): volver a poner el equipo DISPONIBLE
    throw std::logic_error("HU-12 pendiente: desbloquear()");
}
