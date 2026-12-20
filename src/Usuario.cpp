#include "Usuario.h"

#include <algorithm>
#include <stdexcept>

#include "Equipo.h"
#include "Incidencia.h"

std::vector<Usuario*> Usuario::usuarios;

Usuario::Usuario(int id, const std::string& nombre, const std::string& correo, EstadoCuenta estadoCuenta)
    : id(id), nombre(nombre), correo(correo), estadoCuenta(estadoCuenta) {
    usuarios.push_back(this);
}

Usuario::~Usuario() {
    usuarios.erase(std::remove(usuarios.begin(), usuarios.end(), this), usuarios.end());
}

bool Usuario::estaValidado() const { return estadoCuenta == EstadoCuenta::VALIDADA; }

void Usuario::setContrasena(const std::string& nuevaContrasena) {
    if (nuevaContrasena.size() < 4) throw std::invalid_argument("La contraseña debe tener al menos 4 caracteres");
    if (nuevaContrasena.find(';') != std::string::npos)
        throw std::invalid_argument("La contraseña no puede contener el carácter ;");
    contrasena = nuevaContrasena;
}

const std::vector<Usuario*>& Usuario::listarUsuarios() { return usuarios; }

// ----- HU-11 · Jesús -----
std::shared_ptr<Incidencia> Usuario::registrarIncidencia(Equipo& equipo, const std::string& descripcion) {
    // 1. Comprobar la descripción: no puede estar vacía ni romper el fichero CSV
    if (descripcion.find_first_not_of(" \t") == std::string::npos)
        throw std::invalid_argument("La descripción de la avería no puede estar vacía");
    if (descripcion.find(';') != std::string::npos)
        throw std::invalid_argument("La descripción no puede contener el carácter ;");

    // 2. Solo puede haber una incidencia abierta por equipo
    if (equipo.tieneIncidenciaAbierta())
        throw std::runtime_error(equipo.getNombre() + " ya tiene una incidencia abierta");

    // 3. Crear la incidencia (nace ABIERTA) y añadirla al equipo
    auto incidencia = std::make_shared<Incidencia>(equipo, *this, descripcion, Date::hoy());
    equipo.agregarIncidencia(incidencia);

    // 4. HU-12: bloquear el equipo y cancelar sus reservas
    equipo.bloquear();

    // 5. Devolver la incidencia
    return incidencia;
}
