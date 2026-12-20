#include "Tipos.h"

#include <cctype>
#include <cstdio>
#include <ctime>
#include <stdexcept>

Time Time::ahora() {
    std::time_t ahora = std::time(nullptr);
    std::tm* local = std::localtime(&ahora);
    return Time{local->tm_hour, local->tm_min};
}

std::string aTexto(TipoPerfil valor) {
    return valor == TipoPerfil::UCO ? "UCO" : "EXTERNO";
}

std::string aTexto(EstadoCuenta valor) {
    switch (valor) {
        case EstadoCuenta::PENDIENTE: return "PENDIENTE";
        case EstadoCuenta::VALIDADA: return "VALIDADA";
        default: return "RECHAZADA";
    }
}

std::string aTexto(EstadoEquipo valor) {
    switch (valor) {
        case EstadoEquipo::DISPONIBLE: return "DISPONIBLE";
        case EstadoEquipo::EN_MANTENIMIENTO: return "EN_MANTENIMIENTO";
        default: return "AVERIADO";
    }
}

std::string aTexto(EstadoReserva valor) {
    return valor == EstadoReserva::CONFIRMADA ? "CONFIRMADA" : "CANCELADA";
}

std::string aTexto(EstadoIncidencia valor) {
    return valor == EstadoIncidencia::ABIERTA ? "ABIERTA" : "CERRADA";
}

// Comprueba que el texto tiene la misma forma que el patrón ('9' = una cifra)
static bool cumplePatron(const std::string& texto, const std::string& patron) {
    if (texto.size() != patron.size()) return false;
    for (std::size_t i = 0; i < patron.size(); i++) {
        if (patron[i] == '9') {
            if (!std::isdigit(static_cast<unsigned char>(texto[i]))) return false;
        } else if (texto[i] != patron[i]) {
            return false;
        }
    }
    return true;
}

static int diasDelMes(int mes, int anio) {
    const int dias[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool bisiesto = (anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0;
    return (mes == 2 && bisiesto) ? 29 : dias[mes - 1];
}

Date Date::desdeTexto(const std::string& texto) {
    if (!cumplePatron(texto, "99/99/9999"))
        throw std::invalid_argument("La fecha debe tener el formato DD/MM/AAAA");
    Date fecha{std::stoi(texto.substr(0, 2)), std::stoi(texto.substr(3, 2)), std::stoi(texto.substr(6, 4))};
    if (fecha.mes < 1 || fecha.mes > 12 || fecha.dia < 1 || fecha.dia > diasDelMes(fecha.mes, fecha.anio))
        throw std::invalid_argument("La fecha no existe");
    return fecha;
}

Date Date::hoy() {
    std::time_t ahora = std::time(nullptr);
    std::tm* local = std::localtime(&ahora);
    return Date{local->tm_mday, local->tm_mon + 1, local->tm_year + 1900};
}

std::string Date::aTexto() const {
    char texto[40];
    std::snprintf(texto, sizeof(texto), "%02d/%02d/%04d", dia, mes, anio);
    return texto;
}

bool Date::operator==(const Date& otra) const {
    return dia == otra.dia && mes == otra.mes && anio == otra.anio;
}

bool Date::operator<(const Date& otra) const {
    if (anio != otra.anio) return anio < otra.anio;
    if (mes != otra.mes) return mes < otra.mes;
    return dia < otra.dia;
}

Time Time::desdeTexto(const std::string& texto) {
    if (!cumplePatron(texto, "99:99"))
        throw std::invalid_argument("La hora debe tener el formato HH:MM");
    Time tiempo{std::stoi(texto.substr(0, 2)), std::stoi(texto.substr(3, 2))};
    if (tiempo.hora > 23 || tiempo.minuto > 59)
        throw std::invalid_argument("La hora no existe");
    return tiempo;
}

std::string Time::aTexto() const {
    char texto[30];
    std::snprintf(texto, sizeof(texto), "%02d:%02d", hora, minuto);
    return texto;
}

int Time::enMinutos() const { return hora * 60 + minuto; }

bool Time::operator<(const Time& otra) const { return enMinutos() < otra.enMinutos(); }
