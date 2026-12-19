#ifndef ADMINISTRADOR_H
#define ADMINISTRADOR_H

#include "Usuario.h"

class Solicitante;

// Aviso enviado a un usuario (el correo electrónico se simula)
struct Aviso {
    std::string correo;
    std::string asunto;
    std::string mensaje;
};

// Valida las solicitudes de acceso y envía los avisos del sistema
class Administrador : public Usuario {
public:
    Administrador(int id, const std::string& nombre, const std::string& correo, EstadoCuenta estadoCuenta)
        : Usuario(id, nombre, correo, estadoCuenta) {}

    std::string getRol() const override { return "ADMINISTRADOR"; }
    const std::vector<Aviso>& getAvisos() const { return avisos; }

    std::vector<Solicitante*> consultarSolicitudesPendientes() const;                                       // HU-02
    void validarSolicitud(Solicitante& solicitante);                                                        // HU-02
    void rechazarSolicitud(Solicitante& solicitante);                                                       // HU-02
    void enviarAviso(const Usuario& destinatario, const std::string& asunto, const std::string& mensaje);

private:
    std::vector<Aviso> avisos; // avisos enviados en esta sesión
};

#endif
