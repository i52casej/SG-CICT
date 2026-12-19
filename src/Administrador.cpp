#include "Administrador.h"

#include <stdexcept>

#include "Solicitante.h"

// Lo usan HU-02 y HU-12: guarda el aviso en lugar de enviar un correo real
void Administrador::enviarAviso(const Usuario& destinatario, const std::string& asunto, const std::string& mensaje) {
    avisos.push_back(Aviso{destinatario.getCorreo(), asunto, mensaje});
}

// ----- HU-02 · Juan -----
std::vector<Solicitante*> Administrador::consultarSolicitudesPendientes() const {
    // PENDIENTE (HU-02)
    // Recorrer Usuario::listarUsuarios() y quedarse con los Solicitante (dynamic_cast)
    // cuya cuenta esté PENDIENTE
    throw std::logic_error("HU-02 pendiente: consultarSolicitudesPendientes()");
}

void Administrador::validarSolicitud(Solicitante& /*solicitante*/) {
    // PENDIENTE (HU-02)
    // 1. Si la cuenta no está PENDIENTE, lanzar std::runtime_error
    // 2. Cambiar la cuenta a VALIDADA
    // 3. Avisar al solicitante con enviarAviso()
    throw std::logic_error("HU-02 pendiente: validarSolicitud()");
}

void Administrador::rechazarSolicitud(Solicitante& /*solicitante*/) {
    // PENDIENTE (HU-02)
    // Igual que validarSolicitud(), pero la cuenta pasa a RECHAZADA
    throw std::logic_error("HU-02 pendiente: rechazarSolicitud()");
}
