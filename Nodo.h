/**
 * @file Nodo.h
 * @author Juan Ávila de la Haba y Eduardo Calvo Almeida / Grupo A6
 * @brief Estructura base para los elementos de la ListaEnlazada.
 * @version 1.0
 * @date 2026-03-04
 * * @copyright Copyright (c) 2026
 */

#ifndef PR2_NODO_H
#define PR2_NODO_H

/**
 * @class Nodo
 * @brief Representa una celda individual de la lista enlazada genérica.
 */
template<class T>
class Nodo {

public:
    T dato;         ///< Información o dato almacenado en el nodo.
    Nodo *sig = 0;  ///< Puntero al siguiente nodo en la lista.

    /**
     * @brief Constructor del nodo.
     * @param aDato Referencia al dato a almacenar.
     * @param aSig Puntero al siguiente nodo (nullptr si es el último).
     */
    Nodo(T &aDato, Nodo *aSig);
};

template<class T>
Nodo<T>::Nodo(T &aDato, Nodo<T> *aSig) : dato(aDato), sig(aSig) {}

#endif //PR2_NODO_H
