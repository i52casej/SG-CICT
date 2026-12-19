#ifndef EMPRESA_H
#define EMPRESA_H

#include <string>

// Empresa externa con vínculo con la UCO
class Empresa {
public:
    Empresa(int id, const std::string& nombre, const std::string& vinculoUCO)
        : id(id), nombre(nombre), vinculoUCO(vinculoUCO) {}

    int getId() const { return id; }
    std::string getNombre() const { return nombre; }
    std::string getVinculoUCO() const { return vinculoUCO; }

private:
    int id;
    std::string nombre;
    std::string vinculoUCO;
};

#endif
