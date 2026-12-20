// Pruebas de HU-05 · David · baterías PU-03 y PU-04
#include <gtest/gtest.h>

#include <stdexcept>

#include "Equipo.h"
#include "Reserva.h"
#include "Solicitante.h"

// ===== PU-03 · Disponibilidad del equipo (RF10) =====

// Caso normal: la franja ya está ocupada
TEST(PU03_Disponibilidad, FranjaOcupada) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);
    ana.reservar(equipo, Date{10, 1, 2030}, Time{10, 0}, Time{11, 0});

    bool libre = equipo.estaDisponible(Date{10, 1, 2030}, Time{10, 30}, Time{11, 30});

    EXPECT_FALSE(libre);
}

// Caso límite: una franja empieza justo cuando acaba la otra
TEST(PU03_Disponibilidad, FranjasSeguidas) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);
    ana.reservar(equipo, Date{10, 1, 2030}, Time{10, 0}, Time{11, 0});

    bool libre = equipo.estaDisponible(Date{10, 1, 2030}, Time{11, 0}, Time{12, 0});

    EXPECT_TRUE(libre);
}

// Caso de error: el equipo está averiado
TEST(PU03_Disponibilidad, EquipoAveriado) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::AVERIADO, false);

    EXPECT_THROW(ana.reservar(equipo, Date{10, 1, 2030}, Time{10, 0}, Time{11, 0}), std::runtime_error);
}

// ===== PU-04 · Reservar y límite de dos horas (RF9, RF11, RF12) =====

// Caso normal: la reserva queda confirmada
TEST(PU04_Reservar, ReservaConfirmada) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);

    auto reserva = ana.reservar(equipo, Date{10, 1, 2030}, Time{10, 0}, Time{11, 0});

    EXPECT_EQ(reserva->getEstado(), EstadoReserva::CONFIRMADA);
}

// Caso límite: dos horas exactas están permitidas
TEST(PU04_Reservar, DosHorasExactas) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);

    EXPECT_NO_THROW(ana.reservar(equipo, Date{10, 1, 2030}, Time{10, 0}, Time{12, 0}));
}

// Caso de error: más de dos horas en un día
TEST(PU04_Reservar, MasDeDosHoras) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);

    EXPECT_THROW(ana.reservar(equipo, Date{10, 1, 2030}, Time{10, 0}, Time{12, 30}), std::runtime_error);
}

// Caso de error: la reserva es para hoy, pero la hora ya ha pasado
TEST(PU04_Reservar, HoraPasada) {
    Solicitante ana(1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);

    EXPECT_THROW(ana.reservar(equipo, Date::hoy(), Time{0, 0}, Time{1, 0}), std::invalid_argument);
}