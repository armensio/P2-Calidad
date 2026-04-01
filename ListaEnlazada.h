/**
 * @file ListaEnlazada.h
 * @author Juan Ávila de la Haba y Eduardo Calvo Almeida / Grupo A6
 * @brief Implementación de una lista enlazada genérica.
 * @version 1.0
 * @date 2026-03-04
 * * @copyright Copyright (c) 2026
 */

#ifndef PR2_LISTAENLAZADA_H
#define PR2_LISTAENLAZADA_H

#include <stdexcept>
#include "Nodo.h"
#include "Iterador.h"

/**
 * @class ListaEnlazada
 * @brief Estructura de datos que implementa una lista simplemente enlazada.
 * Permite inserción, borrado y recorrido mediante un iterador.
 */
template<class T>
class ListaEnlazada {
private:
    Nodo<T> *cabecera;  ///< Puntero al primer elemento de la lista.
    Nodo<T> *cola;      ///< Puntero al último elemento de la lista.
    int tamL = 0;       ///< Número actual de elementos en la lista.

public:
    /**
     * @brief Constructor por defecto de la lista enlazada.
     */
    ListaEnlazada();
    
    /**
     * @brief Constructor de copia.
     * @param orig Lista origen a copiar.
     */
    ListaEnlazada(const ListaEnlazada& orig);
    
    /**
     * @brief Sobrecarga del operador de asignación.
     * @param origen Lista a asignar.
     * @return Referencia a la lista actual.
     */
    ListaEnlazada<T>& operator=(const ListaEnlazada<T>& origen);
    
    /**
     * @brief Concatena otra lista utilizando el operador +.
     * @param origen Lista a concatenar al final.
     * @return Referencia a la lista resultante.
     */
    ListaEnlazada<T>& operator+(const ListaEnlazada<T>& origen);
    
    /**
     * @brief Devuelve una referencia al primer elemento.
     * @return Referencia al dato almacenado en la cabecera.
     */
    T& inicio();
    
    /**
     * @brief Devuelve una referencia al último elemento.
     * @return Referencia al dato almacenado en la cola.
     */
    T& fin();
    
    /**
     * @brief Devuelve un iterador apuntando al inicio de la lista.
     * @return Iterador inicializado en la cabecera.
     */
    Iterador<T> iterador() const;
    
    /**
     * @brief Inserta un elemento al inicio de la lista.
     * @param _dato Dato a insertar.
     */
    void insertaInicio(T& _dato);
    
    /**
     * @brief Inserta un elemento al final de la lista.
     * @param _dato Dato a insertar.
     */
    void insertaFin(T& _dato);
    
    /**
     * @brief Inserta un elemento justo antes de la posición del iterador.
     * @param i Iterador que indica la posición de referencia.
     * @param _dato Dato a insertar.
     */
    void insertaDelante(Iterador<T> &i, T& _dato);
    
    /**
     * @brief Inserta un elemento justo después de la posición del iterador.
     * @param i Iterador que indica la posición de referencia.
     * @param _dato Dato a insertar.
     */
    void insertaDetras(Iterador<T> &i, T& _dato);
    
    /**
     * @brief Elimina el primer elemento de la lista.
     */
    void borraInicio();
    
    /**
     * @brief Elimina el último elemento de la lista.
     */
    void borraFinal();
    
    /**
     * @brief Elimina el elemento apuntado por el iterador.
     * @param i Iterador que señala el elemento a borrar.
     */
    void borra(const Iterador<T> &i);
    
    /**
     * @brief Devuelve el número de elementos de la lista.
     * @return Cantidad de elementos almacenados.
     */
    unsigned int tam() const;
    
    /**
     * @brief Concatena los elementos de otra lista al final de la actual.
     * @param origen Lista origen de los datos.
     * @return Referencia a la nueva lista combinada.
     */
    ListaEnlazada<T>& concatena(const ListaEnlazada<T> &origen);
    
    /**
     * @brief Destructor de la lista. Libera la memoria de todos los nodos.
     */
    ~ListaEnlazada();
};

template <class T>
ListaEnlazada<T>::ListaEnlazada() : cabecera(0), cola(0) {}

template <class T>
ListaEnlazada<T>::ListaEnlazada(const ListaEnlazada& orig) {
    Nodo<T>* aux = orig.cabecera;
    while (aux) {
        this->insertaFin(aux->dato);
        aux = aux->sig;
    }
}

template<class T>
ListaEnlazada<T>& ListaEnlazada<T>::operator=(const ListaEnlazada<T>& origen) {
    if (this == &origen) // Corregido: comparación de direcciones
        return *this;

    Nodo<T>* aux = cabecera;
    while (aux) {
        aux = aux->sig;
        delete cabecera;
        cabecera = aux;
    }

    aux = origen.cabecera;
    while (aux) {
        this->insertaFin(aux->dato); // CORREGIDO: era insertarFin [cite: 270]
        aux = aux->sig;
    }
    this->tamL = origen.tamL;
    return *this;
}

template<class T>
ListaEnlazada<T>& ListaEnlazada<T>::operator+(const ListaEnlazada<T>& origen) {
    Nodo<T>* aux = origen.cabecera;
    while (aux) {
        this->insertaFin(aux->dato);
        aux = aux->sig;
    }

    return *this;
}

template <class T>
T& ListaEnlazada<T>::inicio() {
    if (cabecera == nullptr) {
        throw std::runtime_error("[ListaEnlazada::inicio] Cabecera es nulo");
    }
    return cabecera->dato;
}

template <class T>
T& ListaEnlazada<T>::fin() {
    if (cola == nullptr) {
        throw std::runtime_error("[ListaEnlazada::final] Cola es nulo");
    }
    return cola->dato;
}

template <class T>
Iterador<T> ListaEnlazada<T>::iterador() const {
    if (cabecera == nullptr) {
        throw std::runtime_error("[ListaEnlazada::iterador] Cabecera es nulo");
    }
    return Iterador<T>(this->cabecera);
}

template <class T>
void ListaEnlazada<T>::insertaInicio(T& _dato) {
    Nodo<T> *nuevo;
    nuevo = new Nodo<T>(_dato, cabecera);

    cabecera = nuevo;

    if (cola == 0)
        cola = cabecera;

    tamL++;
}

template <class T>
void ListaEnlazada<T>::insertaFin(T& _dato) {
    Nodo<T> *nuevo;
    nuevo = new Nodo<T>(_dato, 0);

    if (cola != 0)
        cola->sig = nuevo;

    if (cabecera == 0)
        cabecera = nuevo;

    cola = nuevo;
    tamL++;
}

template <class T>
void ListaEnlazada<T>::insertaDelante(Iterador<T>& i, T& dato) {
    Nodo<T> *anterior = cabecera;
    if (cabecera != cola) {
        while (anterior->sig != i.nodo)
            anterior = anterior->sig;
    }

    Nodo<T> *nuevo = new Nodo<T>(dato, i.nodo);
    anterior->sig = nuevo;

    if (cabecera == 0)
        cabecera = cola = nuevo;

    tamL++;
}

template <class T>
void ListaEnlazada<T>::insertaDetras(Iterador<T>& i, T& dato) {
    Nodo<T> *nuevo = new Nodo<T>(dato, i.nodo);
    nuevo->sig = i.nodo->sig;
    i.nodo->sig = nuevo;

    if (cabecera == 0)
        cabecera = cola = nuevo;

    tamL++;
}

template <class T>
void ListaEnlazada<T>::borraInicio() {

    if (tam() == 0)
        throw std::length_error("La lista está vacía.");

    Nodo<T> *borrado = cabecera;
    cabecera = cabecera->sig;
    delete borrado;

    if (cabecera == 0) {
        cola = 0;
    }
    tamL--;
}

template <class T>
void ListaEnlazada<T>::borraFinal() {

    if (tam() == 0)
        throw std::length_error("La lista está vacía.");

    Nodo<T> *anterior = 0;

    if (cabecera != cola) {
        anterior = cabecera;
        while (anterior->sig != cola) {
            anterior = anterior->sig;
        }
    }

    delete cola;
    cola = anterior;
    if (anterior != 0)
        anterior->sig = 0;
    else
        cabecera = 0;

    tamL--;
}

template<class T>
void ListaEnlazada<T>::borra(const Iterador<T>& i) {

    if (tam() == 0)
        throw std::length_error("La lista está vacía.");

    if(i.nodo == cabecera) {
        borraInicio();
        return;
    }

    if(i.nodo == cola) {
        borraFinal();
        return;
    }

    Nodo<T> *anterior = 0;
    if (cabecera != cola) {
        anterior = cabecera;
        while (anterior->sig != i.nodo) {
            anterior = anterior->sig;
        }
    }

    if (anterior) {
        anterior->sig = i.nodo->sig;
        delete i.nodo;
        tamL--;
    }
}

template<class T>
unsigned int ListaEnlazada<T>::tam() const {
    return (unsigned int)tamL; // Corregido warning de signo [cite: 273]
}

template <class T>
ListaEnlazada<T>::~ListaEnlazada() {
    Nodo<T> *aux = cabecera;
    while (aux != nullptr) {
        Nodo<T> *borrar = aux;
        aux = aux->sig;
        delete borrar;
    }
}

template<class T>
ListaEnlazada<T>& ListaEnlazada<T>::concatena(const ListaEnlazada<T>& origen) {
    ListaEnlazada<T> *unionListas = new ListaEnlazada<T>();

    Nodo<T>* aux = this->cabecera;
    while (aux) {
        unionListas->insertaFin(aux->dato);
        aux = aux->sig;
    }

    Nodo<T>* aux2 = origen.cabecera;
    while (aux2) {
        unionListas->insertaFin(aux2->dato);
        aux2 = aux2->sig;
    }

    return *unionListas;
}


#endif //PR2_LISTAENLAZADA_H
