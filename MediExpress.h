/**
 * @file MediExpress.h
 * @author Juan Ávila de la Haba y Eduardo Calvo Almeida / Grupo A6
 * @brief Clase gestora para vincular laboratorios y medicamentos.
 * @version 1.0
 * @date 2026-03-04
 * * @copyright Copyright (c) 2026
 */

#ifndef PR2_MEDIEXPRESS_H
#define PR2_MEDIEXPRESS_H

#include <string>
#include <ctime>
#include "VDinamico.h"
#include "ListaEnlazada.h"
#include "PaMedicamento.h"
#include "Laboratorio.h"

/**
 * @class MediExpress
 * @brief Administrador central del sistema. 
 * Permite cargar datos desde CSV, buscar e interrelacionar entidades.
 */
class MediExpress {
private:
    VDinamico<PaMedicamento> medicamentos;      ///< Vector dinámico con el catálogo de medicamentos.
    ListaEnlazada<Laboratorio> laboratorios;    ///< Lista de los laboratorios disponibles.

    /**
     * @brief Método interno para procesar el CSV de medicamentos.
     * @param ruta_meds Ruta del archivo.
     */
    void leerMedicamentos(const std::string& ruta_meds);
    
    /**
     * @brief Método interno para procesar el CSV de laboratorios.
     * @param ruta_labs Ruta del archivo.
     */
    void leerLaboratorios(const std::string& ruta_labs);

public:
    /**
     * @brief Constructor que inicializa el sistema cargando los datos.
     * @param ruta_meds Ruta al fichero CSV de medicamentos.
     * @param ruta_labs Ruta al fichero CSV de laboratorios.
     */
    MediExpress(const std::string& ruta_meds, const std::string& ruta_labs);
    
    /**
     * @brief Destructor por defecto.
     */
    ~MediExpress() = default;

    /**
     * @brief Asigna manualmente un laboratorio a un medicamento.
     * @param pa Referencia al medicamento.
     * @param l Puntero al laboratorio.
     */
    void suministrarMed(PaMedicamento& pa, Laboratorio* l);
    
    /**
     * @brief Busca el primer laboratorio cuyo nombre contenga la cadena proporcionada.
     * @param nombre Cadena parcial del nombre del laboratorio a buscar.
     * @return Puntero al laboratorio encontrado, o nullptr si no existe.
     */
    Laboratorio* buscarLab(const std::string& nombre);
    
    /**
     * @brief Busca todos los laboratorios ubicados en una ciudad específica.
     * @param ciudad Localidad a consultar.
     * @return Vector con punteros a los laboratorios coincidentes.
     */
    VDinamico<Laboratorio*> buscarLabCiudad(const std::string& ciudad);
    
    /**
     * @brief Busca medicamentos que contengan cierta palabra en su compuesto/nombre.
     * @param palabra Término de búsqueda.
     * @return Vector de punteros a los medicamentos encontrados.
     */
    VDinamico<PaMedicamento*> buscarCompuesto(const std::string& palabra);
    
    /**
     * @brief Retorna una lista de medicamentos que no tienen laboratorio asignado.
     * @return Vector de punteros a medicamentos sin proveedor.
     */
    VDinamico<PaMedicamento*> getMedicamSinLab();

    /**
     * @brief Cuenta la cantidad total de medicamentos registrados.
     * @return Número de medicamentos.
     */
    unsigned int getNumMedicamentos() const;
    
    /**
     * @brief Cuenta la cantidad total de laboratorios en la lista.
     * @return Número de laboratorios.
     */
    unsigned int getNumLaboratorios() const;
    
    /**
     * @brief Borra de la base de datos todos los laboratorios de una ciudad y desvincula sus medicamentos.
     * @param ciudad Localidad de los laboratorios a eliminar.
     */
    void borrarLaboratorio(const std::string& ciudad);

    /**
     * @brief Muestra por consola una cantidad determinada de medicamentos.
     * @param numMeds Cuántos medicamentos mostrar.
     */
    void mostrarMedicamentos(unsigned int numMeds);
    
    /**
     * @brief Muestra por consola una cantidad determinada de laboratorios.
     * @param numLabs Cuántos laboratorios mostrar.
     */
    void mostrarLaboratorios(unsigned int numLabs);
};

#endif //PR2_MEDIEXPRESS_H