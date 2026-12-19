#ifndef RESERVA_H
#define RESERVA_H

#include <string>

#include "Tipos.h"

class Equipo;
class Solicitante;

// Reserva de un equipo por un solicitante en una fecha y una franja horaria
class Reserva {
public:
    // La reserva no es válida (no está CONFIRMADA) hasta que se llama a confirmar()
    Reserva(Solicitante& solicitante, Equipo& equipo, const Date& fecha, const Time& horaInicio, const Time& horaFin);

    int getId() const { return id; }
    void setId(int nuevoId); // solo para cargar reservas guardadas
    Solicitante& getSolicitante() const { return solicitante; }
    Equipo& getEquipo() const { return equipo; }
    Date getFecha() const { return fecha; }
    Time getHoraInicio() const { return horaInicio; }
    Time getHoraFin() const { return horaFin; }
    EstadoReserva getEstado() const { return estado; }
    bool getSolicitaTecnico() const { return solicitaTecnico; }
    void setSolicitaTecnico(bool valor) { solicitaTecnico = valor; }

    void confirmar();                                                     // HU-05
    float duracionHoras() const;                                          // HU-05
    bool seSolapaCon(const Time& otroInicio, const Time& otroFin) const;  // HU-05
    void cancelar(const std::string& motivo);                             // HU-12

private:
    int id;
    Solicitante& solicitante;
    Equipo& equipo;
    Date fecha;
    Time horaInicio;
    Time horaFin;
    EstadoReserva estado;
    bool solicitaTecnico;

    static int siguienteId;
};

#endif
