#include "Almacen.h"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>

#include "Administrador.h"
#include "Incidencia.h"
#include "Reserva.h"
#include "Solicitante.h"
#include "Tecnico.h"

using Fila = std::vector<std::string>;

static std::vector<Fila> leerCsv(const std::string& ruta, std::size_t columnas) {
    std::ifstream fichero(ruta);
    if (!fichero) throw std::runtime_error("No se puede abrir " + ruta);
    std::vector<Fila> filas;
    std::string linea;
    while (std::getline(fichero, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (linea.empty()) continue;
        Fila fila;
        std::string campo;
        std::istringstream flujo(linea + ";");
        while (std::getline(flujo, campo, ';')) fila.push_back(campo);
        if (fila.size() != columnas) throw std::runtime_error("Línea incorrecta en " + ruta + ": " + linea);
        filas.push_back(fila);
    }
    return filas;
}

static void escribirCsv(const std::string& ruta, const std::vector<Fila>& filas,
                        std::ios::openmode modo = std::ios::trunc) {
    std::ofstream fichero(ruta, std::ios::out | modo);
    for (const Fila& fila : filas) {
        for (std::size_t i = 0; i < fila.size(); i++) {
            if (i > 0) fichero << ';';
            for (char c : fila[i]) fichero << (c == ';' || c == '\n' || c == '\r' ? ',' : c);
        }
        fichero << '\n';
    }
    if (!fichero) throw std::runtime_error("No se puede guardar " + ruta);
}

// Busca qué valor de la enumeración corresponde al texto leído
template <typename Enum>
static Enum leerEnum(const std::string& texto, std::initializer_list<Enum> valores) {
    for (Enum valor : valores)
        if (aTexto(valor) == texto) return valor;
    throw std::runtime_error("Valor desconocido en los datos: " + texto);
}

void Almacen::cargar() {
    bool hayDatos = std::ifstream(carpeta + "/usuarios.csv").good();
    std::string origen = hayDatos ? carpeta : carpeta + "/ejemplo";
    cargarUsuarios(origen);
    cargarEquipos(origen);
    cargarReservas(origen);
    cargarIncidencias(origen);
}

void Almacen::cargarUsuarios(const std::string& origen) {
    for (const Fila& f : leerCsv(origen + "/empresas.csv", 3))
        empresas.push_back(std::make_unique<Empresa>(std::stoi(f[0]), f[1], f[2]));

    for (const Fila& f : leerCsv(origen + "/usuarios.csv", 8)) {
        int id = std::stoi(f[1]);
        EstadoCuenta estado =
            leerEnum(f[4], {EstadoCuenta::PENDIENTE, EstadoCuenta::VALIDADA, EstadoCuenta::RECHAZADA});
        if (f[0] == "ADMINISTRADOR") {
            usuarios.push_back(std::make_unique<Administrador>(id, f[2], f[3], estado));
        } else if (f[0] == "TECNICO") {
            usuarios.push_back(std::make_unique<Tecnico>(id, f[2], f[3], estado));
        } else if (f[0] == "SOLICITANTE") {
            Empresa* empresa = nullptr;
            for (const auto& e : empresas)
                if (!f[6].empty() && e->getId() == std::stoi(f[6])) empresa = e.get();
            TipoPerfil perfil = leerEnum(f[5], {TipoPerfil::UCO, TipoPerfil::EXTERNO});
            usuarios.push_back(std::make_unique<Solicitante>(id, f[2], f[3], estado, perfil, empresa));
        } else {
            throw std::runtime_error("Rol desconocido: " + f[0]);
        }
        usuarios.back()->setContrasena(f[7]);
    }
}

void Almacen::cargarEquipos(const std::string& origen) {
    for (const Fila& f : leerCsv(origen + "/equipos.csv", 7)) {
        EstadoEquipo estado =
            leerEnum(f[5], {EstadoEquipo::DISPONIBLE, EstadoEquipo::EN_MANTENIMIENTO, EstadoEquipo::AVERIADO});
        equipos.push_back(std::make_unique<Equipo>(std::stoi(f[0]), f[1], f[2], f[3], f[4], estado, f[6] == "SI"));
    }
}

void Almacen::cargarReservas(const std::string& origen) {
    for (const Fila& f : leerCsv(origen + "/reservas.csv", 8)) {
        Solicitante* solicitante = dynamic_cast<Solicitante*>(buscarUsuario(std::stoi(f[1])));
        Equipo* equipo = buscarEquipo(std::stoi(f[2]));
        if (solicitante == nullptr || equipo == nullptr)
            throw std::runtime_error("La reserva " + f[0] + " tiene un usuario o un equipo que no existe");
        auto reserva = std::make_shared<Reserva>(*solicitante, *equipo, Date::desdeTexto(f[3]),
                                                 Time::desdeTexto(f[4]), Time::desdeTexto(f[5]));
        reserva->setId(std::stoi(f[0]));
        reserva->setSolicitaTecnico(f[7] == "SI");
        if (leerEnum(f[6], {EstadoReserva::CONFIRMADA, EstadoReserva::CANCELADA}) == EstadoReserva::CONFIRMADA)
            reserva->confirmar();
        solicitante->agregarReserva(reserva);
        equipo->agregarReserva(reserva);
    }
}

void Almacen::cargarIncidencias(const std::string& origen) {
    for (const Fila& f : leerCsv(origen + "/incidencias.csv", 6)) {
        Equipo* equipo = buscarEquipo(std::stoi(f[1]));
        Usuario* autor = buscarUsuario(std::stoi(f[2]));
        if (equipo == nullptr || autor == nullptr)
            throw std::runtime_error("La incidencia " + f[0] + " tiene un usuario o un equipo que no existe");
        auto incidencia = std::make_shared<Incidencia>(*equipo, *autor, f[3], Date::desdeTexto(f[4]));
        incidencia->setId(std::stoi(f[0]));
        incidencia->setEstado(leerEnum(f[5], {EstadoIncidencia::ABIERTA, EstadoIncidencia::CERRADA}));
        equipo->agregarIncidencia(incidencia);
    }
}

void Almacen::guardar() {
    std::vector<Fila> filasEmpresas, filasUsuarios, filasEquipos, filasReservas, filasIncidencias;

    for (const auto& e : empresas)
        filasEmpresas.push_back({std::to_string(e->getId()), e->getNombre(), e->getVinculoUCO()});

    for (const auto& u : usuarios) {
        std::string perfil, empresa;
        if (const Solicitante* s = dynamic_cast<const Solicitante*>(u.get())) {
            perfil = aTexto(s->getTipoPerfil());
            if (s->getEmpresa() != nullptr) empresa = std::to_string(s->getEmpresa()->getId());
        }
        filasUsuarios.push_back({u->getRol(), std::to_string(u->getId()), u->getNombre(), u->getCorreo(),
                                 aTexto(u->getEstadoCuenta()), perfil, empresa, u->getContrasena()});
    }

    for (const auto& e : equipos) {
        filasEquipos.push_back({std::to_string(e->getId()), e->getNombre(), e->getTipo(), e->getLaboratorio(),
                                e->getEdificio(), aTexto(e->getEstado()), e->getRequiereSupervision() ? "SI" : "NO"});
        for (const auto& r : e->getReservas())
            filasReservas.push_back({std::to_string(r->getId()), std::to_string(r->getSolicitante().getId()),
                                     std::to_string(e->getId()), r->getFecha().aTexto(),
                                     r->getHoraInicio().aTexto(), r->getHoraFin().aTexto(), aTexto(r->getEstado()),
                                     r->getSolicitaTecnico() ? "SI" : "NO"});
        for (const auto& i : e->getIncidencias())
            filasIncidencias.push_back({std::to_string(i->getId()), std::to_string(e->getId()),
                                        std::to_string(i->getAutor().getId()), i->getDescripcion(),
                                        i->getFecha().aTexto(), aTexto(i->getEstado())});
    }

    escribirCsv(carpeta + "/empresas.csv", filasEmpresas);
    escribirCsv(carpeta + "/equipos.csv", filasEquipos);
    escribirCsv(carpeta + "/reservas.csv", filasReservas);
    escribirCsv(carpeta + "/incidencias.csv", filasIncidencias);
    escribirCsv(carpeta + "/usuarios.csv", filasUsuarios); // el último: indica que hay datos guardados
}

void Almacen::registrarAccion(const Usuario& usuario, const std::string& accion) const {
    // Se abre con app para añadir al final: las acciones anteriores no se borran
    escribirCsv(carpeta + "/auditoria.csv",
                {{Date::hoy().aTexto(), Time::ahora().aTexto(), usuario.getCorreo(), accion}}, std::ios::app);
}

Usuario* Almacen::buscarUsuario(const std::string& correo) const {
    for (const auto& u : usuarios)
        if (u->getCorreo() == correo) return u.get();
    return nullptr;
}

Usuario* Almacen::buscarUsuario(int id) const {
    for (const auto& u : usuarios)
        if (u->getId() == id) return u.get();
    return nullptr;
}

Equipo* Almacen::buscarEquipo(int id) const {
    for (const auto& e : equipos)
        if (e->getId() == id) return e.get();
    return nullptr;
}

int Almacen::siguienteIdUsuario() const {
    int mayor = 0;
    for (const auto& u : usuarios) mayor = std::max(mayor, u->getId());
    return mayor + 1;
}

int Almacen::siguienteIdEmpresa() const {
    int mayor = 0;
    for (const auto& e : empresas) mayor = std::max(mayor, e->getId());
    return mayor + 1;
}
