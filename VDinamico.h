/**
 * @file VDinamico.h
 * @author Juan Ávila de la Haba y Eduardo Calvo Almeida / Grupo A6
 * @brief Implementación de un Vector Dinámico genérico que se auto-redimensiona.
 * @version 1.0
 * @date 2026-03-04
 * * @copyright Copyright (c) 2026
 */

#ifndef PR2_VDINAMICO_H
#define PR2_VDINAMICO_H

#include <climits>
#include <stdexcept>
#include <algorithm>

template<class T>
class VDinamico {

private:
    unsigned int tamF;  ///< Tamaño físico (memoria reservada).
    unsigned int tamL;  ///< Tamaño lógico (elementos ocupados).
    T* vector;          ///< Array subyacente que almacena los datos.
    
    /**
     * @brief Calcula la siguiente potencia de 2 mayor o igual a n.
     * @param n Valor base.
     * @return Potencia de 2 calculada.
     */
    unsigned int potencia2(unsigned int n) {
        unsigned int pot = 1;
        while (pot < n) pot *= 2;
        return pot;
    }
    
    /**
     * @brief Duplica el tamaño físico del vector.
     */
    void ampliar() {
        tamF *= 2;
        T* vAux = new T[tamF];

        for (unsigned int i = 0; i < tamL; ++i)
            vAux[i] = vector[i];

        delete[] vector;
        vector = vAux;
    }

    /**
     * @brief Reduce a la mitad el tamaño físico del vector.
     */
    void reducir() {
        tamF = tamF / 2;
        T* vAux = new T[tamF];

        for (int i = 0; i < tamL; i++)
            vAux[i] = vector[i];

        delete[] vector;
        vector = vAux;
    }

public:
    /**
     * @brief Constructor por defecto.
     */
    VDinamico();
    
    /**
     * @brief Constructor que inicializa el vector con un tamaño determinado.
     * @param tamLog Tamaño lógico inicial.
     */
    VDinamico(unsigned int tamLog);
    
    /**
     * @brief Constructor de copia.
     * @param origen Vector a copiar.
     */
    VDinamico(const VDinamico<T>& origen);
    
    /**
     * @brief Constructor de copia parcial (subvector).
     * @param origen Vector base.
     * @param posicionInicial Índice de comienzo.
     * @param numElementos Cantidad de elementos a copiar.
     */
    VDinamico(const VDinamico<T>& origen, unsigned int posicionInicial, unsigned int numElementos);
    
    /**
     * @brief Sobrecarga del operador de asignación.
     * @param origen Vector a asignar.
     * @return Referencia al vector actual.
     */
    VDinamico<T>& operator=(const VDinamico<T>& origen);
    
    /**
     * @brief Acceso a un elemento mediante índice.
     * @param pos Posición en el vector.
     * @return Referencia al dato almacenado.
     */
    T& operator[](unsigned int pos) const;
    
    /**
     * @brief Inserta un dato en la posición especificada, desplazando el resto.
     * @param dato Elemento a insertar.
     * @param pos Índice donde insertar (por defecto, al final).
     */
    void insertar(const T& dato, unsigned int pos = UINT_MAX);
    
    /**
     * @brief Borra un elemento de la posición especificada.
     * @param pos Índice del elemento a borrar.
     * @return El elemento que ha sido borrado.
     */
    T borrar(unsigned int pos = UINT_MAX);
    
    /**
     * @brief Ordena los elementos del vector utilizando std::sort.
     */
    void ordenar();
    
    /**
     * @brief Realiza una búsqueda binaria en el vector (requiere vector ordenado).
     * @param dato Elemento a buscar.
     * @return Posición del elemento si se encuentra, -1 en caso contrario.
     */
    int busquedaBin(T& dato);
    
    /**
     * @brief Devuelve el número actual de elementos almacenados.
     * @return Tamaño lógico del vector.
     */
    unsigned int tamLog() const;
    
    /**
     * @brief Destructor del vector dinámico.
     */
    ~VDinamico();
};

template<class T>
VDinamico<T>::VDinamico() {
    tamF = 1;
    tamL = 0;
    vector = new T[tamF];
}

template<class T>
VDinamico<T>::VDinamico(unsigned int tamLog) {
    tamF = potencia2(tamLog);
    vector = new T[tamF];
    tamL = 0;
}

template<class T>
VDinamico<T>::VDinamico(const VDinamico<T> &origen) : tamF(origen.tamF), tamL(origen.tamL) {
    vector = new T[tamF];

    for(unsigned int i = 0; i < tamL; ++i)
        vector[i] = origen.vector[i];
}

template<class T>
VDinamico<T>::VDinamico(const VDinamico<T> &origen, unsigned int posicionInicial, unsigned int numElementos) :
        tamL(numElementos) {

    tamF = potencia2(tamL);
    vector = new T[tamF];

    for (unsigned int i = 0; i < numElementos; ++i)
        vector[i] = origen.vector[posicionInicial + i];
}

template<class T>
VDinamico<T>& VDinamico<T>::operator=(const VDinamico<T> &origen) {
    if(this != &origen) {
        delete[] vector;

        tamL = origen.tamL;
        tamF = origen.tamF;
        vector = new T[tamF];

        for (unsigned int i = 0; i < tamL; ++i)
            vector[i] = origen.vector[i];
    }

    return *this;
}

template<class T>
T &VDinamico<T>::operator[](unsigned int pos) const {

    if (pos >= tamL)
        throw std::out_of_range("operator[]: índice fuera de rango");

    return vector[pos];
}

template<class T>
void VDinamico<T>::insertar(const T &dato, unsigned int pos) {

    if (pos == UINT_MAX)
        pos = tamL;

    if (pos > tamL)
        throw std::out_of_range("insertar(): índice fuera de rango");

    if (tamL >= tamF)
        ampliar();

    for (unsigned int i = tamL; i > pos; i--)
        vector[i] = vector[i - 1];

    vector[pos] = dato;
    tamL++;
}

template<class T>
T VDinamico<T>::borrar(unsigned int pos) {

    if (tamL == 0)
        throw std::out_of_range("borrar(): vector vacío");

    if (pos >= tamL)
        throw std::out_of_range("borrar(): posición inválida");

    if (pos == UINT_MAX)
        pos = tamL - 1;

    T valor = vector[pos];

    for (unsigned int i = pos; i < tamL - 1; ++i) {
        vector[i] = vector[i + 1];
    }

    tamL--;

    if(tamL * 3 < tamF)
        reducir();

    return valor;
}

template<class T>
void VDinamico<T>::ordenar() {
    std::sort(vector, vector + tamL);
}

template<class T>
int VDinamico<T>::busquedaBin(T &dato) {

    if (tamL == 0)
        return -1;

    if (dato < vector[0])
        return -1;

    if (vector[tamL - 1] < dato)
        return -1;

    unsigned int inicio = 0;
    unsigned int fin = tamL;

    while (inicio < fin) {

        unsigned int mitad = inicio + (fin - inicio) / 2;

        if (vector[mitad] < dato) {
            inicio = mitad + 1;
        } else {
            fin = mitad;
        }
    }

    if (inicio < tamL && !(vector[inicio] < dato) && !(dato < vector[inicio]))
        return inicio;

    return -1;
}

template<class T>
unsigned int VDinamico<T>::tamLog() const {
    return tamL;
}

template<class T>
VDinamico<T>::~VDinamico() {
    delete[] vector;
    vector = nullptr;
}

#endif //PR2_VDINAMICO_H