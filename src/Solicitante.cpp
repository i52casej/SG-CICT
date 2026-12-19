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
float Solicitante::horasReservadasEnDia(const Date& /*fecha*/) const {
    // PENDIENTE (HU-05)
    // Sumar duracionHoras() de las reservas CONFIRMADAS de esa fecha
    throw std::logic_error("HU-05 pendiente: horasReservadasEnDia()");
}

void Solicitante::adjuntarSolicitudTecnico(Reserva& /*reserva*/) {
    // PENDIENTE (HU-05)
    // Marcar en la reserva que se solicita un técnico
    throw std::logic_error("HU-05 pendiente: adjuntarSolicitudTecnico()");
}

std::shared_ptr<Reserva> Solicitante::reservar(Equipo& /*equipo*/, const Date& /*fecha*/, const Time& /*horaInicio*/,
                                               const Time& /*horaFin*/) {
    // PENDIENTE (HU-05)
    // 1. Si la cuenta no está validada, lanzar std::runtime_error
    // 2. Si horaFin no es posterior a horaInicio, lanzar std::invalid_argument
    // 3. Si las horas de ese día más las nuevas superan MAX_HORAS_DIA, lanzar std::runtime_error
    // 4. Si !equipo.estaDisponible(...), lanzar std::runtime_error
    // 5. Crear la reserva con std::make_shared
    // 6. Si el equipo requiere supervisión, llamar a adjuntarSolicitudTecnico()
    // 7. Confirmarla, añadirla al equipo y al solicitante, y devolverla
    // HU-07 (después de HU-05): si la franja está ocupada solo por usuarios externos y este usuario
    // es de la UCO, cancelar esas reservas con cancelar() y seguir adelante
    throw std::logic_error("HU-05 pendiente: reservar()");
}
