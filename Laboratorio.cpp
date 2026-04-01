#include "Laboratorio.h"
#include <iostream>

Laboratorio::Laboratorio()
        : id(0), nombreLab(), direccion(), codPostal(), localidad() {}

Laboratorio::Laboratorio(int id_,
                         const std::string &nombre,
                         const std::string &dir,
                         const std::string &codPost,
                         const std::string &loc)
        : id(id_), nombreLab(nombre), direccion(dir), codPostal(codPost), localidad(loc) {}

int Laboratorio::getId() const { return id; }
std::string Laboratorio::getNombreLab() const { return nombreLab; }
std::string Laboratorio::getDireccion() const { return direccion; }
std::string Laboratorio::getCodPostal() const { return codPostal; }
std::string Laboratorio::getLocalidad() const { return localidad; }

void Laboratorio::setId(int id_) { id = id_; }
void Laboratorio::setNombreLab(const std::string &nombre) { nombreLab = nombre; }
void Laboratorio::setDireccion(const std::string &dir) { direccion = dir; }
void Laboratorio::setCodPostal(const std::string &codPost) { codPostal = codPost; }
void Laboratorio::setLocalidad(const std::string &loc) { localidad = loc; }

void Laboratorio::mostrar() const {
    std::cout << "Laboratorio{id=" << id
              << ", nombre='" << nombreLab
              //<< "', dir='" << direccion
              //<< "', CP='" << codPostal
              << "', localidad='" << localidad
              << "'}\n";
}

Laboratorio& Laboratorio::operator=(const Laboratorio &other) {
    id = other.id;
    nombreLab = other.nombreLab;
    direccion = other.direccion;
    codPostal = other.codPostal;
    localidad = other.localidad;
    return *this;
}


bool Laboratorio::operator<(const Laboratorio &other) const {
    return id < other.id;
}