#include "Administrador.h"

#include <stdexcept>

#include "Solicitante.h"

// Lo usan HU-02 y HU-12: guarda el aviso en lugar de enviar un correo real
void Administrador::enviarAviso(const Usuario& destinatario, const std::string& asunto, const std::string& mensaje) {
    avisos.push_back(Aviso{destinatario.getCorreo(), asunto, mensaje});
}

// ----- HU-02 · Juan -----
std::vector<Solicitante*> Administrador::consultarSolicitudesPendientes() const {
    std::vector<Solicitante*> pendientes;
    for (Usuario* usuario : Usuario::listarUsuarios()) {
        Solicitante* solicitante = dynamic_cast<Solicitante*>(usuario);
        if (solicitante != nullptr && solicitante->getEstadoCuenta() == EstadoCuenta::PENDIENTE)
            pendientes.push_back(solicitante);
    }
    return pendientes;
}

void Administrador::validarSolicitud(Solicitante& solicitante) {
    if (solicitante.getEstadoCuenta() != EstadoCuenta::PENDIENTE)
        throw std::runtime_error("La solicitud de " + solicitante.getCorreo() + " no está pendiente");
    solicitante.setEstadoCuenta(EstadoCuenta::VALIDADA);
    enviarAviso(solicitante, "Solicitud de acceso validada",
                "Tu cuenta en SG-CICT ha sido validada. Ya puedes reservar equipos.");
}

void Administrador::rechazarSolicitud(Solicitante& solicitante) {
    if (solicitante.getEstadoCuenta() != EstadoCuenta::PENDIENTE)
        throw std::runtime_error("La solicitud de " + solicitante.getCorreo() + " no está pendiente");
    solicitante.setEstadoCuenta(EstadoCuenta::RECHAZADA);
    enviarAviso(solicitante, "Solicitud de acceso rechazada",
                "Tu solicitud de acceso a SG-CICT ha sido rechazada.");
}
