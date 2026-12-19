#include "Solicitante.h"

#include <stdexcept>

#include "Equipo.h"
#include "Reserva.h"

Solicitante::Solicitante(int id, const std::string& nombre, const std::string& correo, EstadoCuenta estadoCuenta,
                         TipoPerfil tipoPerfil, Empresa* empresa)
    : Usuario(id, nombre, correo, estadoCuenta), tipoPerfil(tipoPerfil), empresa(empresa) {}

// ----- HU-01 · Juan -----
void Solicitante::solicitarAcceso(const std::string& /*nombre*/, const std::string& /*correo*/,
                                  TipoPerfil /*tipoPerfil*/, Empresa* /*empresa*/) {
    // PENDIENTE (HU-01)
    // 1. Si falta el nombre o el correo, lanzar std::invalid_argument
    // 2. Si el correo ya existe en Usuario::listarUsuarios(), lanzar std::runtime_error
    // 3. Si el perfil es UCO y el correo no termina en @uco.es, lanzar std::invalid_argument
    // 4. Si es EXTERNO y no hay empresa, o su vínculo está vacío, lanzar std::invalid_argument
    // 5. Guardar los datos en el objeto y dejar la cuenta PENDIENTE
    throw std::logic_error("HU-01 pendiente: solicitarAcceso()");
}

// ----- HU-05 · David -----
float Solicitante::horasReservadasEnDia(const Date& fecha) const {
    float total = 0;
    for (const auto& reserva : reservas) {
        if (reserva->getEstado() == EstadoReserva::CONFIRMADA && reserva->getFecha() == fecha) total += reserva->duracionHoras();
    }
    return total;
}

void Solicitante::adjuntarSolicitudTecnico(Reserva& reserva) {
    reserva.setSolicitaTecnico(true);
}

std::shared_ptr<Reserva> Solicitante::reservar(Equipo& equipo, const Date& fecha, const Time& horaInicio,
                                               const Time& horaFin) {
    // Comprobaciones
    if (!estaValidado()) throw std::runtime_error("Tu cuenta no está validada");
    if (!(horaInicio < horaFin)) throw std::invalid_argument("La hora de fin debe ser posterior a la de inicio");
    if (fecha < Date::hoy()) throw std::invalid_argument("La fecha ya ha pasado");

    float horasNuevas = (horaFin.enMinutos() - horaInicio.enMinutos()) / 60.0f;
    if (horasReservadasEnDia(fecha) + horasNuevas > MAX_HORAS_DIA)
        throw std::runtime_error("No puedes reservar más de dos horas al día");
    if (!equipo.estaDisponible(fecha, horaInicio, horaFin)) throw std::runtime_error("El equipo no está disponible en esa franja");

    // Creación de la reserva
    auto reserva = std::make_shared<Reserva>(*this, equipo, fecha, horaInicio, horaFin);
    if (equipo.getRequiereSupervision()) adjuntarSolicitudTecnico(*reserva);
    reserva->confirmar();
    equipo.agregarReserva(reserva);
    agregarReserva(reserva);
    return reserva;
}
