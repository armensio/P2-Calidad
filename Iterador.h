/**
 * @file Iterador.h
 * @author Juan Ávila de la Haba y Eduardo Calvo Almeida / Grupo A6
 * @brief Implementación de un iterador genérico para la ListaEnlazada.
 * @version 1.0
 * @date 2026-03-04
 * * @copyright Copyright (c) 2026
 */

#ifndef PR2_ITERADOR_H
#define PR2_ITERADOR_H

#include "Nodo.h"

template<class T>
class ListaEnlazada;

/**
 * @class Iterador
 * @brief Clase que permite recorrer secuencialmente una ListaEnlazada.
 */
template<class T>
class Iterador {
private:
    Nodo<T> *nodo;  ///< Puntero al nodo actual en el recorrido.
    friend class ListaEnlazada<T>;

public:
    /**
     * @brief Constructor a partir de un puntero a Nodo.
     * @param aNodo Puntero al nodo inicial.
     */
    Iterador(Nodo<T>* aNodo);
    
    /**
     * @brief Constructor de copia.
     * @param otro Iterador a copiar.
     */
    Iterador(const Iterador& otro);
    
    /**
     * @brief Operador de asignación por defecto.
     * @param otro Iterador a asignar.
     * @return Referencia al iterador actual.
     */
    Iterador& operator=(const Iterador& otro) = default; 
    
    /**
     * @brief Comprueba si el iterador ha llegado al final de la estructura.
     * @return true si ya no hay más nodos, false en caso contrario.
     */
    bool fin();
    
    /**
     * @brief Avanza el iterador al siguiente nodo.
     */
    void siguiente();
    
    /**
     * @brief Accede al dato almacenado en el nodo actual.
     * @return Referencia al dato del nodo.
     */
    T& dato();
    
    /**
     * @brief Establece el nodo al que apunta el iterador.
     * @param nodo Puntero al nuevo nodo.
     */
    void setNodo(Nodo<T>* nodo);
    
    /**
     * @brief Devuelve el puntero al nodo actual.
     * @return Puntero al nodo.
     */
    Nodo<T>* getNodo();
};

template<class T>
Iterador<T>::Iterador(Nodo<T>* aNodo) : nodo(aNodo) {}

template<class T>
Iterador<T>::Iterador(const Iterador<T>& otro) : nodo(otro.nodo) {}

template<class T>
bool Iterador<T>::fin() { return nodo == 0; }

template<class T>
void Iterador<T>::siguiente() {
    nodo = nodo->sig;
}

template<class T>
T& Iterador<T>::dato() {
    return nodo->dato;
}

template<class T>
void Iterador<T>::setNodo(Nodo<T>* nodo) {
    this->nodo = nodo;
}

template<class T>
Nodo<T>* Iterador<T>::getNodo() {
    return nodo;
}

#endif //PR2_ITERADOR_H
