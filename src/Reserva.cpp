#include "Reserva.h"

#include <stdexcept>

#include "Administrador.h"
#include "Equipo.h"
#include "Solicitante.h"

int Reserva::siguienteId = 1;

Reserva::Reserva(Solicitante& solicitante, Equipo& equipo, const Date& fecha, const Time& horaInicio,
                 const Time& horaFin)
    : id(siguienteId++), solicitante(solicitante), equipo(equipo), fecha(fecha), horaInicio(horaInicio),
      horaFin(horaFin), estado(EstadoReserva::CANCELADA), solicitaTecnico(false) {}

void Reserva::setId(int nuevoId) {
    id = nuevoId;
    if (id >= siguienteId) siguienteId = id + 1;
}

// En la base porque lo necesitan HU-05, HU-12 y la carga de datos
void Reserva::confirmar() { estado = EstadoReserva::CONFIRMADA; }

// ----- HU-05 · David -----
float Reserva::duracionHoras() const {
    // PENDIENTE (HU-05): diferencia entre horaFin y horaInicio, en horas (usar enMinutos())
    throw std::logic_error("HU-05 pendiente: duracionHoras()");
}

bool Reserva::seSolapaCon(const Time& /*otroInicio*/, const Time& /*otroFin*/) const {
    // PENDIENTE (HU-05)
    // Dos franjas se solapan si cada una empieza antes de que termine la otra.
    // 10:00-11:00 y 11:00-12:00 NO se solapan.
    throw std::logic_error("HU-05 pendiente: seSolapaCon()");
}

// ----- HU-12 · Jesús -----
void Reserva::cancelar(const std::string& /*motivo*/) {
    // PENDIENTE (HU-12)
    // 1. Buscar un Administrador en Usuario::listarUsuarios() (dynamic_cast)
    // 2. Cambiar el estado a CANCELADA
    // 3. Avisar al solicitante con enviarAviso(): equipo, fecha, franja y motivo
    throw std::logic_error("HU-12 pendiente: cancelar()");
}
