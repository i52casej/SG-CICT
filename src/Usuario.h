#ifndef USUARIO_H
#define USUARIO_H

#include <memory>
#include <string>
#include <vector>

#include "Tipos.h"

class Equipo;
class Incidencia;

// Clase abstracta: persona registrada en el sistema
class Usuario {
public:
    Usuario(int id, const std::string& nombre, const std::string& correo, EstadoCuenta estadoCuenta);
    virtual ~Usuario();
    Usuario(const Usuario&) = delete;
    Usuario& operator=(const Usuario&) = delete;

    virtual std::string getRol() const = 0;

    int getId() const { return id; }
    std::string getNombre() const { return nombre; }
    std::string getCorreo() const { return correo; }
    EstadoCuenta getEstadoCuenta() const { return estadoCuenta; }
    void setEstadoCuenta(EstadoCuenta nuevoEstado) { estadoCuenta = nuevoEstado; }

    bool estaValidado() const;
    void setContrasena(const std::string& nuevaContrasena); // lanza invalid_argument si no es válida
    bool comprobarContrasena(const std::string& intento) const { return intento == contrasena; }
    std::string getContrasena() const { return contrasena; } // solo para guardarla en el fichero
    std::shared_ptr<Incidencia> registrarIncidencia(Equipo& equipo, const std::string& descripcion); // HU-11

    static const std::vector<Usuario*>& listarUsuarios();

protected:
    int id;
    std::string nombre;
    std::string correo;
    EstadoCuenta estadoCuenta;

private:
    std::string contrasena; // sin cifrar: esta versión es una demostración
    static std::vector<Usuario*> usuarios; // todos los usuarios que existen
};

#endif
