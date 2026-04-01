/**
 * @file PaMedicamento.h
 * @author Juan Ávila de la Haba y Eduardo Calvo Almeida / Grupo A6
 * @brief Entidad que representa el Principio Activo de un medicamento.
 * @version 1.0
 * @date 2026-03-04
 * * @copyright Copyright (c) 2026
 */

#ifndef PR2_PAMEDICAMENTO_H
#define PR2_PAMEDICAMENTO_H

#include <string>
#include "Laboratorio.h"

/**
 * @class PaMedicamento
 * @brief Almacena la información de un medicamento, incluyendo el laboratorio que lo provee.
 */
class PaMedicamento {

private:
    int id_num;             ///< Identificador numérico.
    std::string id_alpha;   ///< Identificador alfanumérico.
    std::string nombre;     ///< Nombre del principio activo.
    Laboratorio* serve;     ///< Puntero al laboratorio que suministra este medicamento.

public:

    /**
     * @brief Constructor por defecto.
     */
    PaMedicamento();
    
    /**
     * @brief Constructor con ID numérico.
     * @param id_num Identificador numérico.
     */
    PaMedicamento(int id_num);
    
    /**
     * @brief Constructor con ambos identificadores.
     * @param id_num Identificador numérico.
     * @param id_alpha Identificador alfanumérico.
     */
    PaMedicamento(int id_num, std::string id_alpha);
    
    /**
     * @brief Constructor sin laboratorio asignado.
     * @param id_num Identificador numérico.
     * @param id_alpha Identificador alfanumérico.
     * @param nombre Nombre del compuesto.
     */
    PaMedicamento(int id_num, std::string id_alpha, std::string nombre);
    
    /**
     * @brief Constructor completo.
     * @param id_num Identificador numérico.
     * @param id_alpha Identificador alfanumérico.
     * @param nombre Nombre del compuesto.
     * @param serve Puntero al laboratorio suministrador.
     */
    PaMedicamento(int id_num, std::string id_alpha, std::string nombre, Laboratorio* serve);
    
    /**
     * @brief Constructor de copia.
     * @param origen Objeto a copiar.
     */
    PaMedicamento(const PaMedicamento& origen);

    /**
     * @brief Muestra los datos del medicamento por consola.
     */
    void mostrar() const;

    /**
     * @brief Devuelve el ID numérico.
     * @return Entero con el ID.
     */
    int getIdNum() const { return id_num; }

    /**
     * @brief Asigna un nuevo ID numérico.
     * @param idNum Nuevo identificador.
     */
    void setIdNum(int idNum) { id_num = idNum; }

    /**
     * @brief Devuelve el ID alfanumérico.
     * @return String con el ID alfanumérico.
     */
    const std::string &getIdAlpha() const { return id_alpha; }

    /**
     * @brief Asigna un nuevo ID alfanumérico.
     * @param idAlpha Nuevo identificador.
     */
    void setIdAlpha(std::string &idAlpha) { id_alpha = idAlpha; }

    /**
     * @brief Devuelve el nombre comercial o principio activo.
     * @return String con el nombre.
     */
    const std::string &getNombre() const { return nombre; }

    /**
     * @brief Modifica el nombre del medicamento.
     * @param nombre Nuevo nombre.
     */
    void setNombre(const std::string &nombre) { PaMedicamento::nombre = nombre; }

    /**
     * @brief Vincula el medicamento a un laboratorio suministrador.
     * @param l Puntero al laboratorio.
     */
    void servidoPor(Laboratorio *l);

    /**
     * @brief Devuelve el laboratorio asignado a este medicamento.
     * @return Puntero al laboratorio (nullptr si no tiene asignado).
     */
    Laboratorio* getLaboratorio() { return serve; }

    /**
     * @brief Sobrecarga del operador de asignación.
     * @param other Medicamento a asignar.
     * @return Referencia al objeto actual.
     */
    PaMedicamento& operator=(const PaMedicamento& other);
    
    /**
     * @brief Compara medicamentos por su ID numérico.
     * @param other Medicamento a comparar.
     * @return true si el actual tiene un ID menor.
     */
    bool operator<(const PaMedicamento& other) const;

};

#endif //PR2_PAMEDICAMENTO_H
