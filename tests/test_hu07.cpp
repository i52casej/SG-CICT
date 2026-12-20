// Pruebas de HU-07 · David · batería PU-07
#include <gtest/gtest.h>

#include <stdexcept>

#include "Administrador.h"
#include "Equipo.h"
#include "Reserva.h"
#include "Solicitante.h"

// Caso normal: la UCO desplaza a un externo, que recibe un aviso
TEST(PU07_Prioridad, UCODesplazaAExterno) {
    Administrador admin(1, "Admin", "admin@uco.es", EstadoCuenta::VALIDADA);
    Solicitante ana(2, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Solicitante luis(3, "Luis", "luis@empresa.example", EstadoCuenta::VALIDADA, TipoPerfil::EXTERNO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);
    auto externa = luis.reservar(equipo, Date{10, 1, 2030}, Time{10, 0}, Time{11, 0});

    auto uco = ana.reservar(equipo, Date{10, 1, 2030}, Time{10, 0}, Time{11, 0});

    EXPECT_EQ(uco->getEstado(), EstadoReserva::CONFIRMADA);
    EXPECT_EQ(externa->getEstado(), EstadoReserva::CANCELADA);
    EXPECT_EQ(admin.getAvisos().size(), 1u);
}

// Caso límite: la franja coincide con un externo y con otra persona de la UCO. No se cancela nada
TEST(PU07_Prioridad, ExternoYUCOEnLaMismaFranja) {
    Administrador admin(1, "Admin", "admin@uco.es", EstadoCuenta::VALIDADA);
    Solicitante ana(2, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Solicitante eva(3, "Eva", "eva@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Solicitante luis(4, "Luis", "luis@empresa.example", EstadoCuenta::VALIDADA, TipoPerfil::EXTERNO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);
    auto externa = luis.reservar(equipo, Date{10, 1, 2030}, Time{10, 0}, Time{11, 0});
    eva.reservar(equipo, Date{10, 1, 2030}, Time{11, 0}, Time{12, 0});

    EXPECT_THROW(ana.reservar(equipo, Date{10, 1, 2030}, Time{10, 0}, Time{12, 0}), std::runtime_error);
    EXPECT_EQ(externa->getEstado(), EstadoReserva::CONFIRMADA);
}

// Caso de error: un externo no puede quitarle la franja a la UCO
TEST(PU07_Prioridad, ExternoNoDesplazaAUCO) {
    Solicitante ana(2, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Solicitante luis(3, "Luis", "luis@empresa.example", EstadoCuenta::VALIDADA, TipoPerfil::EXTERNO);
    Equipo equipo(1, "Centrífuga", "Centrífuga", "Lab 1", "Edificio A", EstadoEquipo::DISPONIBLE, false);
    ana.reservar(equipo, Date{10, 1, 2030}, Time{10, 0}, Time{11, 0});

    EXPECT_THROW(luis.reservar(equipo, Date{10, 1, 2030}, Time{10, 0}, Time{11, 0}), std::runtime_error);
}
