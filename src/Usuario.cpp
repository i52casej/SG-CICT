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
std::shared_ptr<Incidencia> Usuario::registrarIncidencia(Equipo& /*equipo*/, const std::string& /*descripcion*/) {
    // PENDIENTE (HU-11)
    // 1. Si la descripción está vacía, lanzar std::invalid_argument
    // 2. Si equipo.tieneIncidenciaAbierta(), lanzar std::runtime_error
    // 3. Crear la incidencia con std::make_shared y añadirla al equipo
    // 4. Llamar a equipo.bloquear()
    // 5. Devolver la incidencia
    throw std::logic_error("HU-11 pendiente: registrarIncidencia()");
}
