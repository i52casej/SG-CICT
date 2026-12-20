// Pruebas de HU-02 · Juan · baterías PU-01 y PU-02
#include <gtest/gtest.h>

#include <algorithm>
#include <stdexcept>

#include "Administrador.h"
#include "Empresa.h"
#include "Solicitante.h"

// Devuelve true si el solicitante aparece en la lista de pendientes
static bool contiene(const std::vector<Solicitante*>& lista, const Solicitante* s) {
    return std::find(lista.begin(), lista.end(), s) != lista.end();
}

// ===== PU-01 · Consultar solicitudes pendientes (RF5) =====

// Caso normal: solo salen los solicitantes con la cuenta PENDIENTE
TEST(PU01_ConsultarPendientes, DevuelveSoloLosSolicitantesPendientes) {
    Administrador admin(1, "Admin", "admin@uco.es", EstadoCuenta::VALIDADA);
    Empresa empresa(1, "Lab S.L.", "Proyecto social con la UCO");
    Solicitante pendienteUCO(2, "Ana", "ana@uco.es", EstadoCuenta::PENDIENTE, TipoPerfil::UCO);
    Solicitante pendienteExt(3, "Luis", "luis@lab.example", EstadoCuenta::PENDIENTE, TipoPerfil::EXTERNO, &empresa);
    Solicitante validado(4, "Eva", "eva@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);
    Solicitante rechazado(5, "Pepe", "pepe@uco.es", EstadoCuenta::RECHAZADA, TipoPerfil::UCO);

    auto pendientes = admin.consultarSolicitudesPendientes();

    EXPECT_EQ(pendientes.size(), 2u);
    EXPECT_TRUE(contiene(pendientes, &pendienteUCO));
    EXPECT_TRUE(contiene(pendientes, &pendienteExt));
    EXPECT_FALSE(contiene(pendientes, &validado));
    EXPECT_FALSE(contiene(pendientes, &rechazado));
}

// Caso límite: no hay ninguna solicitud pendiente
TEST(PU01_ConsultarPendientes, ListaVaciaSiNoHayPendientes) {
    Administrador admin(1, "Admin", "admin@uco.es", EstadoCuenta::VALIDADA);
    Solicitante validado(2, "Eva", "eva@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);

    EXPECT_TRUE(admin.consultarSolicitudesPendientes().empty());
}

// Caso límite: un usuario que no es solicitante no sale aunque esté PENDIENTE
TEST(PU01_ConsultarPendientes, IgnoraUsuariosQueNoSonSolicitantes) {
    Administrador admin(1, "Admin", "admin@uco.es", EstadoCuenta::VALIDADA);
    Administrador otroAdminPendiente(2, "Otro", "otro@uco.es", EstadoCuenta::PENDIENTE);

    EXPECT_TRUE(admin.consultarSolicitudesPendientes().empty());
}

// ===== PU-02 · Validar y rechazar solicitudes (RF6) =====

// Caso normal: validar deja la cuenta VALIDADA y avisa al solicitante
TEST(PU02_ValidarRechazar, ValidarCambiaEstadoYEnviaAviso) {
    Administrador admin(1, "Admin", "admin@uco.es", EstadoCuenta::VALIDADA);
    Solicitante ana(2, "Ana", "ana@uco.es", EstadoCuenta::PENDIENTE, TipoPerfil::UCO);

    admin.validarSolicitud(ana);

    EXPECT_EQ(ana.getEstadoCuenta(), EstadoCuenta::VALIDADA);
    EXPECT_TRUE(ana.estaValidado());
    ASSERT_EQ(admin.getAvisos().size(), 1u);
    EXPECT_EQ(admin.getAvisos()[0].correo, "ana@uco.es");
    EXPECT_EQ(admin.getAvisos()[0].asunto, "Solicitud de acceso validada");
}

// Caso normal: rechazar deja la cuenta RECHAZADA y avisa al solicitante
TEST(PU02_ValidarRechazar, RechazarCambiaEstadoYEnviaAviso) {
    Administrador admin(1, "Admin", "admin@uco.es", EstadoCuenta::VALIDADA);
    Solicitante luis(2, "Luis", "luis@uco.es", EstadoCuenta::PENDIENTE, TipoPerfil::UCO);

    admin.rechazarSolicitud(luis);

    EXPECT_EQ(luis.getEstadoCuenta(), EstadoCuenta::RECHAZADA);
    EXPECT_FALSE(luis.estaValidado());
    ASSERT_EQ(admin.getAvisos().size(), 1u);
    EXPECT_EQ(admin.getAvisos()[0].asunto, "Solicitud de acceso rechazada");
}

// Caso normal: una solicitud ya resuelta deja de aparecer como pendiente
TEST(PU02_ValidarRechazar, LaSolicitudResueltaDejaDeEstarPendiente) {
    Administrador admin(1, "Admin", "admin@uco.es", EstadoCuenta::VALIDADA);
    Solicitante ana(2, "Ana", "ana@uco.es", EstadoCuenta::PENDIENTE, TipoPerfil::UCO);

    admin.validarSolicitud(ana);

    EXPECT_FALSE(contiene(admin.consultarSolicitudesPendientes(), &ana));
}

// Caso de error: no se puede validar una cuenta que ya está validada
TEST(PU02_ValidarRechazar, ErrorAlValidarCuentaYaValidada) {
    Administrador admin(1, "Admin", "admin@uco.es", EstadoCuenta::VALIDADA);
    Solicitante eva(2, "Eva", "eva@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);

    EXPECT_THROW(admin.validarSolicitud(eva), std::runtime_error);
    EXPECT_TRUE(admin.getAvisos().empty()); // no se envía ningún aviso
}

// Caso de error: no se puede rechazar una cuenta que ya está rechazada
TEST(PU02_ValidarRechazar, ErrorAlRechazarCuentaYaRechazada) {
    Administrador admin(1, "Admin", "admin@uco.es", EstadoCuenta::VALIDADA);
    Solicitante pepe(2, "Pepe", "pepe@uco.es", EstadoCuenta::RECHAZADA, TipoPerfil::UCO);

    EXPECT_THROW(admin.rechazarSolicitud(pepe), std::runtime_error);
    EXPECT_EQ(pepe.getEstadoCuenta(), EstadoCuenta::RECHAZADA); // el estado no cambia
}

// Caso de error: no se puede rechazar una cuenta ya validada
TEST(PU02_ValidarRechazar, ErrorAlRechazarCuentaYaValidada) {
    Administrador admin(1, "Admin", "admin@uco.es", EstadoCuenta::VALIDADA);
    Solicitante eva(2, "Eva", "eva@uco.es", EstadoCuenta::VALIDADA, TipoPerfil::UCO);

    EXPECT_THROW(admin.rechazarSolicitud(eva), std::runtime_error);
    EXPECT_EQ(eva.getEstadoCuenta(), EstadoCuenta::VALIDADA);
}

// ===== HU-01 · Solicitar acceso (bloque 2, pruebas añadidas tras corregir un error) =====

// Caso normal: un usuario de la UCO con correo @uco.es queda PENDIENTE
TEST(HU01_SolicitarAcceso, UsuarioUCOQuedaPendiente) {
    Solicitante nuevo(10, "", "", EstadoCuenta::PENDIENTE, TipoPerfil::UCO);

    nuevo.solicitarAcceso("Ana", "ana.nueva@uco.es", TipoPerfil::UCO, nullptr);

    EXPECT_EQ(nuevo.getCorreo(), "ana.nueva@uco.es");
    EXPECT_EQ(nuevo.getEstadoCuenta(), EstadoCuenta::PENDIENTE);
}

// Caso de error: un usuario de la UCO no puede usar un correo de otro dominio
TEST(HU01_SolicitarAcceso, ErrorCorreoNoUCO) {
    Solicitante nuevo(10, "", "", EstadoCuenta::PENDIENTE, TipoPerfil::UCO);

    EXPECT_THROW(nuevo.solicitarAcceso("Ana", "ana@gmail.com", TipoPerfil::UCO, nullptr), std::invalid_argument);
}

// Caso de error (error corregido): un externo no puede dejar vacío el nombre de la empresa
TEST(HU01_SolicitarAcceso, ErrorExternoSinNombreDeEmpresa) {
    Empresa sinNombre(9, "", "Proyecto social con la UCO");
    Solicitante nuevo(10, "", "", EstadoCuenta::PENDIENTE, TipoPerfil::EXTERNO);

    EXPECT_THROW(nuevo.solicitarAcceso("Luis", "luis@lab.example", TipoPerfil::EXTERNO, &sinNombre),
                 std::invalid_argument);
}
