#include <exception>
#include <iostream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

#include "Administrador.h"
#include "Almacen.h"
#include "Incidencia.h"
#include "Reserva.h"
#include "Solicitante.h"
#include "Tecnico.h"

// Lee una línea; si se cierra la entrada, termina el programa
static std::string preguntar(const std::string& texto) {
    std::cout << texto;
    std::string respuesta;
    if (!std::getline(std::cin, respuesta)) throw std::runtime_error("Entrada cerrada");
    if (!respuesta.empty() && respuesta.back() == '\r') respuesta.pop_back();
    return respuesta;
}

static int aNumero(const std::string& texto) {
    if (texto.empty() || texto.size() > 6 || texto.find_first_not_of("0123456789") != std::string::npos) return -1;
    return std::stoi(texto);
}

static void mostrarCatalogo() {
    std::cout << "\n--- Catálogo de equipos ---\n";
    for (const Equipo* e : Equipo::listarEquipos())
        std::cout << e->getId() << ". " << e->getNombre() << " (" << e->getTipo() << ") | " << e->getLaboratorio()
                  << ", " << e->getEdificio() << " | " << aTexto(e->getEstado())
                  << (e->getRequiereSupervision() ? " | requiere supervisión" : "") << "\n";
}

static Equipo& elegirEquipo(const Almacen& almacen) {
    mostrarCatalogo();
    Equipo* equipo = almacen.buscarEquipo(aNumero(preguntar("Número del equipo: ")));
    if (equipo == nullptr) throw std::invalid_argument("Ese equipo no existe");
    return *equipo;
}

static void mostrarReservas(const Solicitante& solicitante) {
    std::cout << "\n--- Mis reservas ---\n";
    if (solicitante.getReservas().empty()) std::cout << "No tienes reservas.\n";
    for (const auto& r : solicitante.getReservas())
        std::cout << r->getId() << ". " << r->getEquipo().getNombre() << " | " << r->getFecha().aTexto() << " "
                  << r->getHoraInicio().aTexto() << "-" << r->getHoraFin().aTexto() << " | "
                  << aTexto(r->getEstado()) << (r->getSolicitaTecnico() ? " | con solicitud de técnico" : "") << "\n";
}

static std::vector<std::shared_ptr<Reserva>> reservasConfirmadas(const Equipo& equipo) {
    std::vector<std::shared_ptr<Reserva>> confirmadas;
    for (const auto& r : equipo.getReservas())
        if (r->getEstado() == EstadoReserva::CONFIRMADA) confirmadas.push_back(r);
    return confirmadas;
}

// Auditoría (RNF4): anota las reservas que estaban confirmadas antes de la acción y ya no lo están
static void registrarCancelaciones(const Usuario& usuario, const Almacen& almacen,
                                   const std::vector<std::shared_ptr<Reserva>>& antes) {
    for (const auto& r : antes)
        if (r->getEstado() == EstadoReserva::CANCELADA)
            almacen.registrarAccion(usuario, "Cancelada la reserva " + std::to_string(r->getId()) + " de " +
                                                 r->getSolicitante().getCorreo());
}

static void reservarEquipo(Solicitante& solicitante, Almacen& almacen) { // HU-05
    Equipo& equipo = elegirEquipo(almacen);
    Date fecha = Date::desdeTexto(preguntar("Fecha (DD/MM/AAAA): "));
    Time inicio = Time::desdeTexto(preguntar("Hora de inicio (HH:MM): "));
    Time fin = Time::desdeTexto(preguntar("Hora de fin (HH:MM): "));
    auto antes = reservasConfirmadas(equipo);
    auto reserva = solicitante.reservar(equipo, fecha, inicio, fin);
    almacen.guardar();
    almacen.registrarAccion(solicitante, "Reserva " + std::to_string(reserva->getId()) + " de " + equipo.getNombre());
    registrarCancelaciones(solicitante, almacen, antes);
    std::cout << "Reserva " << reserva->getId() << " confirmada.\n";
    if (reserva->getSolicitaTecnico()) std::cout << "Se ha adjuntado la solicitud de técnico de apoyo.\n";
}

static void registrarIncidencia(Usuario& usuario, Almacen& almacen) { // HU-11 y HU-12
    Equipo& equipo = elegirEquipo(almacen);
    auto antes = reservasConfirmadas(equipo);
    auto incidencia = usuario.registrarIncidencia(equipo, preguntar("Descripción de la avería: "));
    almacen.guardar();
    almacen.registrarAccion(usuario, "Incidencia " + std::to_string(incidencia->getId()) + " en " + equipo.getNombre());
    registrarCancelaciones(usuario, almacen, antes);
    std::cout << "Incidencia " << incidencia->getId() << " registrada. El equipo queda "
              << aTexto(equipo.getEstado()) << ".\n";
}

static void gestionarSolicitudes(Administrador& administrador, Almacen& almacen) { // HU-02
    auto pendientes = administrador.consultarSolicitudesPendientes();
    std::cout << "\n--- Solicitudes pendientes ---\n";
    if (pendientes.empty()) {
        std::cout << "No hay solicitudes pendientes.\n";
        return;
    }
    for (std::size_t i = 0; i < pendientes.size(); i++) {
        std::cout << i + 1 << ". " << pendientes[i]->getNombre() << " | " << pendientes[i]->getCorreo() << " | "
                  << aTexto(pendientes[i]->getTipoPerfil());
        if (const Empresa* empresa = pendientes[i]->getEmpresa())
            std::cout << " | " << empresa->getNombre() << " (" << empresa->getVinculoUCO() << ")";
        std::cout << "\n";
    }
    int numero = aNumero(preguntar("Número de la solicitud (0 para volver): "));
    if (numero == 0) return;
    if (numero < 0 || numero > static_cast<int>(pendientes.size()))
        throw std::invalid_argument("Esa solicitud no existe");
    Solicitante& elegido = *pendientes[numero - 1];
    std::string decision = preguntar("¿Validar (V) o rechazar (R)? ");
    if (decision == "V" || decision == "v") {
        administrador.validarSolicitud(elegido);
    } else if (decision == "R" || decision == "r") {
        administrador.rechazarSolicitud(elegido);
    } else {
        throw std::invalid_argument("Opción no válida");
    }
    almacen.guardar();
    almacen.registrarAccion(administrador, "Cuenta " + aTexto(elegido.getEstadoCuenta()) + ": " + elegido.getCorreo());
    std::cout << "La cuenta de " << elegido.getNombre() << " queda " << aTexto(elegido.getEstadoCuenta()) << ".\n";
}

static void solicitarAcceso(Almacen& almacen) { // HU-01
    std::cout << "\n--- Solicitar acceso ---\n";
    std::string perfil = preguntar("¿Eres de la UCO (U) o de una empresa externa (E)? ");
    bool esUCO = perfil == "U" || perfil == "u";
    if (!esUCO && perfil != "E" && perfil != "e") throw std::invalid_argument("Opción no válida");
    std::string nombre = preguntar("Nombre: ");
    std::string correo = preguntar("Correo: ");
    std::string contrasena = preguntar("Contraseña (mínimo 4 caracteres): ");
    std::unique_ptr<Empresa> empresa;
    if (!esUCO) {
        std::string nombreEmpresa = preguntar("Empresa: ");
        std::string vinculo = preguntar("Vínculo con la UCO (proyecto social, artículo o prácticas): ");
        empresa = std::make_unique<Empresa>(almacen.siguienteIdEmpresa(), nombreEmpresa, vinculo);
    }
    auto solicitante = std::make_unique<Solicitante>(almacen.siguienteIdUsuario(), "", "", EstadoCuenta::PENDIENTE,
                                                     TipoPerfil::UCO);
    solicitante->setContrasena(contrasena);
    solicitante->solicitarAcceso(nombre, correo, esUCO ? TipoPerfil::UCO : TipoPerfil::EXTERNO, empresa.get());
    if (empresa != nullptr) almacen.agregarEmpresa(std::move(empresa));
    const Usuario& nuevo = *solicitante; // sigue siendo válido después de moverlo al almacén
    almacen.agregarUsuario(std::move(solicitante));
    almacen.guardar();
    almacen.registrarAccion(nuevo, "Solicitud de acceso");
    std::cout << "Solicitud enviada. Tu cuenta queda PENDIENTE hasta que la valide el administrador.\n";
}

static void cambiarEstado(Tecnico& tecnico, Almacen& almacen) { // HU-09
    Equipo& equipo = elegirEquipo(almacen);
    std::cout << "1. DISPONIBLE\n2. EN_MANTENIMIENTO\n3. AVERIADO\n";
    int opcion = aNumero(preguntar("Nuevo estado: "));
    if (opcion < 1 || opcion > 3) throw std::invalid_argument("Estado no válido");
    const EstadoEquipo estados[] = {EstadoEquipo::DISPONIBLE, EstadoEquipo::EN_MANTENIMIENTO, EstadoEquipo::AVERIADO};
    tecnico.cambiarEstadoEquipo(equipo, estados[opcion - 1]);
    almacen.guardar();
    almacen.registrarAccion(tecnico, equipo.getNombre() + " pasa a " + aTexto(equipo.getEstado()));
    std::cout << equipo.getNombre() << " queda " << aTexto(equipo.getEstado()) << ".\n";
}

static void cerrarIncidencia(Tecnico& tecnico, Almacen& almacen) { // HU-12
    std::cout << "\n--- Incidencias abiertas ---\n";
    std::vector<std::shared_ptr<Incidencia>> abiertas;
    for (const Equipo* equipo : Equipo::listarEquipos())
        for (const auto& incidencia : equipo->getIncidencias())
            if (incidencia->estaAbierta()) abiertas.push_back(incidencia);
    if (abiertas.empty()) {
        std::cout << "No hay incidencias abiertas.\n";
        return;
    }
    for (std::size_t i = 0; i < abiertas.size(); i++)
        std::cout << i + 1 << ". " << abiertas[i]->getEquipo().getNombre() << " | "
                  << abiertas[i]->getFecha().aTexto() << " | " << abiertas[i]->getDescripcion() << "\n";
    int numero = aNumero(preguntar("Número de la incidencia (0 para volver): "));
    if (numero == 0) return;
    if (numero < 0 || numero > static_cast<int>(abiertas.size()))
        throw std::invalid_argument("Esa incidencia no existe");
    Incidencia& elegida = *abiertas[numero - 1];
    tecnico.cerrarIncidencia(elegida);
    almacen.guardar();
    almacen.registrarAccion(tecnico, "Cerrada la incidencia " + std::to_string(elegida.getId()));
    std::cout << "Incidencia cerrada. " << elegida.getEquipo().getNombre() << " queda "
              << aTexto(elegida.getEquipo().getEstado()) << ".\n";
}

static void mostrarAvisos() {
    std::cout << "\n--- Avisos enviados en esta sesión ---\n";
    bool hay = false;
    for (const Usuario* usuario : Usuario::listarUsuarios()) {
        const Administrador* administrador = dynamic_cast<const Administrador*>(usuario);
        if (administrador == nullptr) continue;
        for (const Aviso& aviso : administrador->getAvisos()) {
            std::cout << "Para " << aviso.correo << " | " << aviso.asunto << " | " << aviso.mensaje << "\n";
            hay = true;
        }
    }
    if (!hay) std::cout << "No se ha enviado ningún aviso.\n";
}

// Ejecuta una opción del menú. Devuelve false cuando el usuario cierra la sesión
static bool ejecutarOpcion(Usuario& usuario, Almacen& almacen, const std::string& opcion) {
    Solicitante* solicitante = dynamic_cast<Solicitante*>(&usuario);
    Administrador* administrador = dynamic_cast<Administrador*>(&usuario);
    Tecnico* tecnico = dynamic_cast<Tecnico*>(&usuario);

    if (opcion == "0") return false;
    if (opcion == "1") mostrarCatalogo();
    else if (opcion == "2" && solicitante != nullptr) reservarEquipo(*solicitante, almacen);
    else if (opcion == "3" && solicitante != nullptr) mostrarReservas(*solicitante);
    else if (opcion == "4" && administrador == nullptr) registrarIncidencia(usuario, almacen);
    else if (opcion == "5" && administrador != nullptr) gestionarSolicitudes(*administrador, almacen);
    else if (opcion == "6" && administrador != nullptr) mostrarAvisos();
    else if (opcion == "7" && tecnico != nullptr) cambiarEstado(*tecnico, almacen);
    else if (opcion == "8" && tecnico != nullptr) cerrarIncidencia(*tecnico, almacen);
    else std::cout << "Opción no válida.\n";
    return true;
}

static void menuUsuario(Usuario& usuario, Almacen& almacen) {
    bool sesionAbierta = true;
    while (sesionAbierta) {
        std::cout << "\n===== SG-CICT | " << usuario.getNombre() << " (" << usuario.getRol() << ") =====\n";
        std::cout << "1. Consultar catálogo\n";
        if (usuario.getRol() == "SOLICITANTE") std::cout << "2. Reservar equipo\n3. Mis reservas\n";
        if (usuario.getRol() != "ADMINISTRADOR") std::cout << "4. Registrar incidencia\n";
        if (usuario.getRol() == "ADMINISTRADOR") std::cout << "5. Validar solicitudes de acceso\n6. Ver avisos enviados\n";
        if (usuario.getRol() == "TECNICO") std::cout << "7. Cambiar estado de un equipo\n8. Cerrar incidencia\n";
        std::cout << "0. Cerrar sesión\n";
        std::string opcion = preguntar("Opción: ");
        try {
            sesionAbierta = ejecutarOpcion(usuario, almacen, opcion);
        } catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << "\n";
        }
        if (!std::cin) return;
    }
}

static void iniciarSesion(Almacen& almacen) {
    Usuario* usuario = almacen.buscarUsuario(preguntar("Correo: "));
    std::string contrasena = preguntar("Contraseña: ");
    if (usuario == nullptr || !usuario->comprobarContrasena(contrasena))
        throw std::invalid_argument("Correo o contraseña incorrectos");
    if (!usuario->estaValidado())
        throw std::runtime_error("Tu cuenta está " + aTexto(usuario->getEstadoCuenta()) + ": no puedes entrar");
    menuUsuario(*usuario, almacen);
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    try {
        Almacen almacen(argc > 1 ? argv[1] : "src/datos");
        almacen.cargar();
        while (std::cin) {
            std::cout << "\n========== SG-CICT · Menú principal ==========\n";
            std::cout << "1. Iniciar sesión\n2. Solicitar acceso\n0. Salir\n";
            std::string opcion = preguntar("Opción: ");
            if (opcion == "0") break;
            try {
                if (opcion == "1") iniciarSesion(almacen);
                else if (opcion == "2") solicitarAcceso(almacen);
                else std::cout << "Opción no válida.\n";
            } catch (const std::exception& error) {
                std::cout << "Error: " << error.what() << "\n";
            }
        }
    } catch (const std::exception& error) {
        std::cerr << "\nError: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
