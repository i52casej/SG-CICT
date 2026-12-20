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
    if (tipoPerfil == TipoPerfil::EXTERNO &&
        (empresa == nullptr || empresa->getNombre().empty() || empresa->getVinculoUCO().empty()))
        throw std::invalid_argument("Un usuario externo debe indicar su empresa y su vínculo con la UCO");

    // La cuenta queda pendiente hasta que la valide el administrador (HU-02)
    this->nombre = nombre;
    this->correo = correo;
    this->tipoPerfil = tipoPerfil;
    this->empresa = (tipoPerfil == TipoPerfil::EXTERNO) ? empresa : nullptr;
    estadoCuenta = EstadoCuenta::PENDIENTE;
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
    if (fecha == Date::hoy() && horaInicio < Time::ahora()) throw std::invalid_argument("La hora de inicio ya ha pasado");
    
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
