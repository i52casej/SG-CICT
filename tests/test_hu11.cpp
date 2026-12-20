// Pruebas de HU-11 y HU-12 · Jesús · baterías PU-05 y PU-06
#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>

#include "Administrador.h"
#include "Equipo.h"
#include "Incidencia.h"
#include "Reserva.h"
#include "Solicitante.h"
#include "Tecnico.h"

// Crea una reserva CONFIRMADA sin pasar por reservar(), para poder usar fechas pasadas
static std::shared_ptr<Reserva> reservaConfirmada(Solicitante& solicitante, Equipo& equipo, const Date& fecha) {
    auto reserva = std::make_shared<Reserva>(solicitante, equipo, fecha, Time{10, 0}, Time{11, 0});
    reserva->confirmar();
    equipo.agregarReserva(reserva);
    solicitante.agregarReserva(reserva);
    return reserva;
}

// ===== PU-05 · Registrar incidencia (HU-11, RF22) =====

// Caso normal: la incidencia queda abierta y el equipo, averiado
TEST(PU05_RegistrarIncidencia, IncidenciaRegistrada) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);

    auto incidencia = ana.registrarIncidencia(equipo, "No arranca el rotor");

    EXPECT_EQ(incidencia->getEstado(), EstadoIncidencia::ABIERTA);
    EXPECT_EQ(incidencia->getFecha(), Date::hoy());
    EXPECT_TRUE(equipo.tieneIncidenciaAbierta());
    EXPECT_EQ(equipo.getEstado(), EstadoEquipo::AVERIADO);
}

// Caso límite: tras cerrar la primera incidencia se puede registrar otra en el mismo equipo
TEST(PU05_RegistrarIncidencia, NuevaTrasCerrarLaAnterior) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Tecnico pepe(2, "Pepe", "pepe@uco.es", EstadoCuenta::VALIDADA);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);
    auto primera = ana.registrarIncidencia(equipo, "No arranca el rotor");
    pepe.cerrarIncidencia(*primera);

    EXPECT_NO_THROW(ana.registrarIncidencia(equipo, "Vibra demasiado"));
    EXPECT_EQ(equipo.getIncidencias().size(), 2u);
}

// Caso de error: la descripción está vacía o solo tiene espacios
TEST(PU05_RegistrarIncidencia, DescripcionVacia) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);

    EXPECT_THROW(ana.registrarIncidencia(equipo, ""), std::invalid_argument);
    EXPECT_THROW(ana.registrarIncidencia(equipo, "   "), std::invalid_argument);
    EXPECT_EQ(equipo.getEstado(), EstadoEquipo::DISPONIBLE);
}

// Caso de error: la descripción tiene un ; y rompería el fichero de incidencias
TEST(PU05_RegistrarIncidencia, DescripcionConPuntoYComa) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);

    EXPECT_THROW(ana.registrarIncidencia(equipo, "No arranca; hace ruido"), std::invalid_argument);
}

// Caso de error: el equipo ya tiene una incidencia abierta
TEST(PU05_RegistrarIncidencia, YaHayIncidenciaAbierta) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);
    ana.registrarIncidencia(equipo, "No arranca el rotor");

    EXPECT_THROW(ana.registrarIncidencia(equipo, "Vibra demasiado"), std::runtime_error);
    EXPECT_EQ(equipo.getIncidencias().size(), 1u);
}

// ===== PU-06 · Bloqueo y desbloqueo del equipo (HU-12, RF17, RF23, RF24, RF25) =====

// Caso normal: la reserva futura se cancela y el solicitante recibe el aviso
TEST(PU06_Bloqueo, CancelaReservaFuturaYAvisa) {
    Administrador admin(1, "Admin", "admin@uco.es", EstadoCuenta::VALIDADA);
    Solicitante ana(2, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);
    auto reserva = ana.reservar(equipo, Date{10, 1, 2030}, Time{10, 0}, Time{11, 0});

    ana.registrarIncidencia(equipo, "No arranca el rotor");

    EXPECT_EQ(reserva->getEstado(), EstadoReserva::CANCELADA);
    ASSERT_EQ(admin.getAvisos().size(), 1u);
    EXPECT_EQ(admin.getAvisos()[0].correo, "ana@uco.es");
    EXPECT_EQ(admin.getAvisos()[0].asunto, "Reserva cancelada");
}

// Caso límite: la reserva de hoy se cancela, pero la de ayer no se toca
TEST(PU06_Bloqueo, HoySeCancelaAyerNo) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);
    Date hoy = Date::hoy();
    Date ayer{2, 1, 2020}; // cualquier fecha pasada sirve
    auto deHoy = reservaConfirmada(ana, equipo, hoy);
    auto deAyer = reservaConfirmada(ana, equipo, ayer);

    equipo.bloquear();

    EXPECT_EQ(deHoy->getEstado(), EstadoReserva::CANCELADA);
    EXPECT_EQ(deAyer->getEstado(), EstadoReserva::CONFIRMADA);
}

// Caso normal: al cerrar la incidencia, el equipo vuelve a estar disponible y se puede reservar
TEST(PU06_Bloqueo, CerrarIncidenciaDesbloquea) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Tecnico pepe(2, "Pepe", "pepe@uco.es", EstadoCuenta::VALIDADA);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);
    auto incidencia = ana.registrarIncidencia(equipo, "No arranca el rotor");

    pepe.cerrarIncidencia(*incidencia);

    EXPECT_EQ(incidencia->getEstado(), EstadoIncidencia::CERRADA);
    EXPECT_EQ(equipo.getEstado(), EstadoEquipo::DISPONIBLE);
    EXPECT_NO_THROW(ana.reservar(equipo, Date{10, 1, 2030}, Time{10, 0}, Time{11, 0}));
}

// Caso de error: con la incidencia abierta no se puede reservar el equipo
TEST(PU06_Bloqueo, NoSePuedeReservarBloqueado) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);
    ana.registrarIncidencia(equipo, "No arranca el rotor");

    EXPECT_THROW(ana.reservar(equipo, Date{10, 1, 2030}, Time{10, 0}, Time{11, 0}), std::runtime_error);
}

// Caso de error: cerrar dos veces la misma incidencia
TEST(PU06_Bloqueo, CerrarIncidenciaYaCerrada) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Tecnico pepe(2, "Pepe", "pepe@uco.es", EstadoCuenta::VALIDADA);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);
    auto incidencia = ana.registrarIncidencia(equipo, "No arranca el rotor");
    pepe.cerrarIncidencia(*incidencia);

    EXPECT_THROW(pepe.cerrarIncidencia(*incidencia), std::runtime_error);
}

// Caso de error: cancelar una reserva que ya estaba cancelada
TEST(PU06_Bloqueo, CancelarReservaYaCancelada) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);
    auto reserva = ana.reservar(equipo, Date{10, 1, 2030}, Time{10, 0}, Time{11, 0});
    reserva->cancelar("prueba");

    EXPECT_THROW(reserva->cancelar("prueba"), std::runtime_error);
}

// ===== HU-09 · Cambiar estado del equipo (RF19, CU11) =====

// Caso normal: el técnico pone el equipo en mantenimiento
TEST(HU09_CambiarEstado, PonerEnMantenimiento) {
    Tecnico pepe(1, "Pepe", "pepe@uco.es", EstadoCuenta::VALIDADA);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);

    pepe.cambiarEstadoEquipo(equipo, EstadoEquipo::EN_MANTENIMIENTO);

    EXPECT_EQ(equipo.getEstado(), EstadoEquipo::EN_MANTENIMIENTO);
}

// Caso límite: tras cerrar la incidencia ya se puede marcar como disponible
TEST(HU09_CambiarEstado, DisponibleTrasCerrarIncidencia) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Tecnico pepe(2, "Pepe", "pepe@uco.es", EstadoCuenta::VALIDADA);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);
    auto incidencia = ana.registrarIncidencia(equipo, "No arranca el rotor");
    pepe.cerrarIncidencia(*incidencia);
    pepe.cambiarEstadoEquipo(equipo, EstadoEquipo::EN_MANTENIMIENTO);

    EXPECT_NO_THROW(pepe.cambiarEstadoEquipo(equipo, EstadoEquipo::DISPONIBLE));
    EXPECT_EQ(equipo.getEstado(), EstadoEquipo::DISPONIBLE);
}

// Caso de error: con una incidencia abierta no se puede marcar como disponible
TEST(HU09_CambiarEstado, DisponibleConIncidenciaAbierta) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Tecnico pepe(2, "Pepe", "pepe@uco.es", EstadoCuenta::VALIDADA);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);
    ana.registrarIncidencia(equipo, "No arranca el rotor");

    EXPECT_THROW(pepe.cambiarEstadoEquipo(equipo, EstadoEquipo::DISPONIBLE), std::runtime_error);
    EXPECT_EQ(equipo.getEstado(), EstadoEquipo::AVERIADO);
}
