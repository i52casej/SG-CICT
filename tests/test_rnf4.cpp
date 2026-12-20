#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include "Almacen.h"
#include "Solicitante.h"

// RNF4: registro de auditoría. Se escribe en la carpeta actual y se borra al terminar
class RNF4_Auditoria : public ::testing::Test {
protected:
    void SetUp() override { std::remove("auditoria.csv"); }
    void TearDown() override { std::remove("auditoria.csv"); }

    std::vector<std::string> leerLineas() {
        std::ifstream fichero("auditoria.csv");
        std::vector<std::string> lineas;
        std::string linea;
        while (std::getline(fichero, linea)) lineas.push_back(linea);
        return lineas;
    }

    Almacen almacen{"."};
    Solicitante ana{1, "Ana", "ana@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO};
};

// Caso normal: la línea lleva la fecha, la hora, el usuario y la acción
TEST_F(RNF4_Auditoria, GuardaFechaHoraUsuarioYAccion) {
    almacen.registrarAccion(ana, "Reserva 1");
    auto lineas = leerLineas();
    ASSERT_EQ(lineas.size(), 1u);
    EXPECT_EQ(lineas[0].substr(0, 10), Date::hoy().aTexto());
    EXPECT_EQ(lineas[0].substr(16), ";ana@uco.es;Reserva 1");
}

// Caso límite: una acción nueva no borra las anteriores
TEST_F(RNF4_Auditoria, ConservaLasAccionesAnteriores) {
    almacen.registrarAccion(ana, "Reserva 1");
    almacen.registrarAccion(ana, "Reserva 2");
    auto lineas = leerLineas();
    ASSERT_EQ(lineas.size(), 2u);
    EXPECT_NE(lineas[0].find("Reserva 1"), std::string::npos);
    EXPECT_NE(lineas[1].find("Reserva 2"), std::string::npos);
}
