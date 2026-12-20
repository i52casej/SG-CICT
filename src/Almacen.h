#ifndef ALMACEN_H
#define ALMACEN_H

#include <memory>
#include <string>
#include <vector>

#include "Empresa.h"
#include "Equipo.h"
#include "Usuario.h"

// Persistencia: guarda y carga los datos en ficheros CSV separados por ';'
class Almacen {
public:
    explicit Almacen(const std::string& carpeta) : carpeta(carpeta) {}

    void cargar();  // si no hay datos guardados, usa los de la carpeta ejemplo
    void guardar();
    // Auditoría (RNF4): añade una línea con la fecha, la hora, el usuario y la acción
    void registrarAccion(const Usuario& usuario, const std::string& accion) const;

    Usuario* buscarUsuario(const std::string& correo) const; // nullptr si no existe
    Equipo* buscarEquipo(int id) const;                      // nullptr si no existe
    int siguienteIdUsuario() const;
    int siguienteIdEmpresa() const;
    void agregarUsuario(std::unique_ptr<Usuario> usuario) { usuarios.push_back(std::move(usuario)); }
    void agregarEmpresa(std::unique_ptr<Empresa> empresa) { empresas.push_back(std::move(empresa)); }

private:
    std::string carpeta;
    // El orden importa: los equipos y usuarios se destruyen antes que las empresas
    std::vector<std::unique_ptr<Empresa>> empresas;
    std::vector<std::unique_ptr<Usuario>> usuarios;
    std::vector<std::unique_ptr<Equipo>> equipos;

    Usuario* buscarUsuario(int id) const;
    void cargarUsuarios(const std::string& origen);
    void cargarEquipos(const std::string& origen);
    void cargarReservas(const std::string& origen);
    void cargarIncidencias(const std::string& origen);
};

#endif
