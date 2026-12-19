#include "Solicitante.h"

#include <stdexcept>

#include "Equipo.h"
#include "Reserva.h"

Solicitante::Solicitante(int id, const std::string& nombre, const std::string& correo, EstadoCuenta estadoCuenta,
                         TipoPerfil tipoPerfil, Empresa* empresa)
    : Usuario(id, nombre, correo, estadoCuenta), tipoPerfil(tipoPerfil), empresa(empresa) {}

// ----- HU-01 · Juan -----
void Solicitante::solicitarAcceso(const std::string& nombre, const std::string& correo, TipoPerfil tipoPerfil,
                                  Empresa* empresa) {
    // El nombre y el correo son obligatorios
    if (nombre.empty() || correo.empty())
        throw std::invalid_argument("El nombre y el correo son obligatorios");

    // No puede haber dos cuentas con el mismo correo (este objeto también está en la lista: se salta)
    for (const Usuario* usuario : Usuario::listarUsuarios())
        if (usuario != this && usuario->getCorreo() == correo)
            throw std::runtime_error("Ya existe una cuenta con el correo " + correo);

    // Los usuarios de la UCO se identifican con su correo institucional
    const std::string dominioUCO = "@uco.es";
    bool correoUCO = correo.size() > dominioUCO.size() &&
                     correo.compare(correo.size() - dominioUCO.size(), dominioUCO.size(), dominioUCO) == 0;
    if (tipoPerfil == TipoPerfil::UCO && !correoUCO)
        throw std::invalid_argument("Un usuario de la UCO debe usar un correo @uco.es");

    // Los externos indican su empresa y su vínculo con la UCO
    if (tipoPerfil == TipoPerfil::EXTERNO && (empresa == nullptr || empresa->getVinculoUCO().empty()))
        throw std::invalid_argument("Un usuario externo debe indicar su empresa y su vínculo con la UCO");

    // La cuenta queda pendiente hasta que la valide el administrador (HU-02)
    this->nombre = nombre;
    this->correo = correo;
    this->tipoPerfil = tipoPerfil;
    this->empresa = (tipoPerfil == TipoPerfil::EXTERNO) ? empresa : nullptr;
    estadoCuenta = EstadoCuenta::PENDIENTE;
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
