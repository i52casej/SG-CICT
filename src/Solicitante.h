#ifndef SOLICITANTE_H
#define SOLICITANTE_H

#include "Empresa.h"
#include "Usuario.h"

class Reserva;

// Usuario de la UCO o de una empresa externa que reserva equipos
class Solicitante : public Usuario {
public:
    static constexpr float MAX_HORAS_DIA = 2.0f; // RF12

    Solicitante(int id, const std::string& nombre, const std::string& correo, EstadoCuenta estadoCuenta,
                TipoPerfil tipoPerfil, Empresa* empresa = nullptr);

    std::string getRol() const override { return "SOLICITANTE"; }
    TipoPerfil getTipoPerfil() const { return tipoPerfil; }
    Empresa* getEmpresa() const { return empresa; }
    const std::vector<std::shared_ptr<Reserva>>& getReservas() const { return reservas; }
    void agregarReserva(const std::shared_ptr<Reserva>& reserva) { reservas.push_back(reserva); }

    bool esUCO() const { return tipoPerfil == TipoPerfil::UCO; }
    void solicitarAcceso(const std::string& nombre, const std::string& correo, TipoPerfil tipoPerfil,
                         Empresa* empresa); // HU-01
    std::shared_ptr<Reserva> reservar(Equipo& equipo, const Date& fecha, const Time& horaInicio,
                                      const Time& horaFin); // HU-05
    void adjuntarSolicitudTecnico(Reserva& reserva);        // HU-05
    float horasReservadasEnDia(const Date& fecha) const;    // HU-05

private:
    void aplicarPrioridad(Equipo& equipo, const Date& fecha, const Time& horaInicio, const Time& horaFin); // HU-07
    TipoPerfil tipoPerfil;
    Empresa* empresa; // nullptr si es de la UCO
    std::vector<std::shared_ptr<Reserva>> reservas;
};

#endif
