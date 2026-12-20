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
    return (horaFin.enMinutos() - horaInicio.enMinutos()) / 60.0f;
}

bool Reserva::seSolapaCon(const Time& otroInicio, const Time& otroFin) const {
    return horaInicio < otroFin && otroInicio < horaFin;
}

// ----- HU-12 · Jesús -----
void Reserva::cancelar(const std::string& motivo) {
    if (estado == EstadoReserva::CANCELADA)
        throw std::runtime_error("La reserva " + std::to_string(id) + " ya está cancelada");

    // 1. Buscar al administrador, que es quien envía los avisos del sistema
    Administrador* administrador = nullptr;
    for (Usuario* usuario : Usuario::listarUsuarios()) {
        administrador = dynamic_cast<Administrador*>(usuario);
        if (administrador != nullptr) break;
    }

    // 2. Cancelar la reserva
    estado = EstadoReserva::CANCELADA;

    // 3. Avisar al solicitante (si no hay administrador, la reserva se cancela igual, sin aviso)
    if (administrador != nullptr)
        administrador->enviarAviso(solicitante, "Reserva cancelada",
                                   "Tu reserva de " + equipo.getNombre() + " del " + fecha.aTexto() + " de " +
                                       horaInicio.aTexto() + " a " + horaFin.aTexto() +
                                       " ha sido cancelada. Motivo: " + motivo + ".");
}
