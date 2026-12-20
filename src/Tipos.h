#ifndef TIPOS_H
#define TIPOS_H

#include <string>

// Enumeraciones del diagrama de clases
enum class TipoPerfil { UCO, EXTERNO };
enum class EstadoCuenta { PENDIENTE, VALIDADA, RECHAZADA };
enum class EstadoEquipo { DISPONIBLE, EN_MANTENIMIENTO, AVERIADO };
enum class EstadoReserva { CONFIRMADA, CANCELADA };
enum class EstadoIncidencia { ABIERTA, CERRADA };

std::string aTexto(TipoPerfil valor);
std::string aTexto(EstadoCuenta valor);
std::string aTexto(EstadoEquipo valor);
std::string aTexto(EstadoReserva valor);
std::string aTexto(EstadoIncidencia valor);

// Fecha en formato DD/MM/AAAA
struct Date {
    int dia;
    int mes;
    int anio;

    static Date desdeTexto(const std::string& texto); // lanza invalid_argument
    static Date hoy();
    std::string aTexto() const;
    bool operator==(const Date& otra) const;
    bool operator<(const Date& otra) const;
};

// Hora en formato HH:MM
struct Time {
    int hora;
    int minuto;

    static Time desdeTexto(const std::string& texto); // lanza invalid_argument
    static Time ahora();
    std::string aTexto() const;
    int enMinutos() const; // minutos desde las 00:00
    bool operator<(const Time& otra) const;
};

#endif
