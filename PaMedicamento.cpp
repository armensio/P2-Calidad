#include <iostream>
#include "PaMedicamento.h"

PaMedicamento::PaMedicamento() {}

PaMedicamento::PaMedicamento(int id_num) {
    this->id_num = id_num;
    this->id_alpha = "";
    this->nombre = "";
    this->serve = nullptr;
}

PaMedicamento::PaMedicamento(int id_num, std::string id_alpha) {
    this->id_num = id_num;
    this->id_alpha = id_alpha;
    this->nombre = "";
    this->serve = nullptr;
}

PaMedicamento::PaMedicamento(int id_num, std::string id_alpha, std::string nombre) {
    this->id_num = id_num;
    this->id_alpha = id_alpha;
    this->nombre = nombre;
    this->serve = nullptr;
}

PaMedicamento::PaMedicamento(int id_num, std::string id_alpha, std::string nombre, Laboratorio *serve) {
    this->id_num = id_num;
    this->id_alpha = id_alpha;
    this->nombre = nombre;
    this->serve = serve;
}

PaMedicamento::PaMedicamento(const PaMedicamento &origen) {
    id_num = origen.id_num;
    id_alpha = origen.id_alpha;
    nombre = origen.nombre;
    serve = origen.serve;
}

void PaMedicamento::servidoPor(Laboratorio *l) {
    serve = l;
}

PaMedicamento& PaMedicamento::operator=(const PaMedicamento &other) {
    id_num = other.id_num;
    id_alpha = other.id_alpha;
    nombre = other.nombre;
    serve = other.serve;
    return *this;
}

bool PaMedicamento::operator<(const PaMedicamento &other) const {
    return id_num < other.id_num;
}

void PaMedicamento::mostrar() const {
    std::cout << "PaMedicamento{id=" << id_num
              << ", alpha='" << id_alpha
              << "', nombre='" << nombre;
    if(serve != nullptr)
        std::cout << "', lab:" << serve->getId();
    else
        std::cout << "', lab: no asignado";

    std::cout << "}" << std::endl;
}