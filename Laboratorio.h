/**
 * @file Laboratorio.h
 * @author Juan Ávila de la Haba y Eduardo Calvo Almeida / Grupo A6
 * @brief Entidad que representa un laboratorio farmacéutico.
 * @version 1.0
 * @date 2026-03-04
 * * @copyright Copyright (c) 2026
 */

#ifndef PR2_LABORATORIO_H
#define PR2_LABORATORIO_H

#include <string>
#include <iostream>

/**
 * @class Laboratorio
 * @brief Clase que almacena la información de un laboratorio y permite su gestión.
 */
class Laboratorio {
private:
    int id;                 ///< Identificador único numérico del laboratorio.
    std::string nombreLab;  ///< Nombre comercial del laboratorio.
    std::string direccion;  ///< Dirección postal.
    std::string codPostal;  ///< Código postal.
    std::string localidad;  ///< Ciudad donde se ubica.

public:
    /**
     * @brief Constructor por defecto.
     */
    Laboratorio();

    /**
     * @brief Constructor parametrizado.
     * @param id Identificador.
     * @param nombre Nombre comercial.
     * @param dir Dirección.
     * @param codPost Código postal.
     * @param loc Localidad.
     */
    Laboratorio(int id, const std::string &nombre,
                const std::string &dir,
                const std::string &codPost,
                const std::string &loc);

    /**
     * @brief Constructor de copia generado por defecto.
     * @param other Objeto original a copiar.
     */
    Laboratorio(const Laboratorio& other) = default;

    /**
     * @brief Devuelve el identificador del laboratorio.
     * @return ID numérico.
     */
    int getId() const;
    
    /**
     * @brief Devuelve el nombre del laboratorio.
     * @return String con el nombre.
     */
    std::string getNombreLab() const;
    
    /**
     * @brief Devuelve la dirección.
     * @return String con la dirección.
     */
    std::string getDireccion() const;
    
    /**
     * @brief Devuelve el código postal.
     * @return String con el código postal.
     */
    std::string getCodPostal() const;
    
    /**
     * @brief Devuelve la ciudad o localidad.
     * @return String con la localidad.
     */
    std::string getLocalidad() const;

    /**
     * @brief Asigna un nuevo ID.
     * @param id Nuevo identificador.
     */
    void setId(int id);
    
    /**
     * @brief Asigna un nuevo nombre.
     * @param nombre Nuevo nombre del laboratorio.
     */
    void setNombreLab(const std::string &nombre);
    
    /**
     * @brief Asigna una nueva dirección.
     * @param dir Nueva dirección postal.
     */
    void setDireccion(const std::string &dir);
    
    /**
     * @brief Asigna un nuevo código postal.
     * @param codPost Nuevo código.
     */
    void setCodPostal(const std::string &codPost);
    
    /**
     * @brief Asigna una nueva localidad.
     * @param loc Nueva ciudad.
     */
    void setLocalidad(const std::string &loc);

    /**
     * @brief Sobrecarga del operador de asignación.
     * @param other Laboratorio a asignar.
     * @return Referencia al objeto modificado.
     */
    Laboratorio& operator=(const Laboratorio& other);
    
    /**
     * @brief Compara laboratorios según su ID.
     * @param other Laboratorio a comparar.
     * @return true si el actual tiene menor ID.
     */
    bool operator<(const Laboratorio& other) const;

    /**
     * @brief Imprime por pantalla los datos básicos del laboratorio.
     */
    void mostrar() const;
};

#endif //PR2_LABORATORIO_H