/**
 * @file main.cpp
 * @author Juan Ávila de la Haba y Eduardo Calvo Almeida / Grupo A6
 * @brief Punto de entrada de la aplicación para testeo del sistema.
 * @version 1.0
 * @date 2026-03-04
 * * @copyright Copyright (c) 2026
 */
#include <iostream>
#include "MediExpress.h"

/**
 * @brief Función auxiliar para imprimir una lista de enteros en la consola.
 * Utilizada exclusivamente en el Programa de Prueba I.
 * @param l Referencia a la lista enlazada de enteros a mostrar.
 */
void mostrarListaEnteros(ListaEnlazada<int> &l) {
    Iterador<int> iterador = l.iterador();
    std::cout << "[ ";
    while(!iterador.fin()) {
        std::cout << iterador.dato() << " ";
        iterador.siguiente();
    }
    std::cout << "]" << std::endl;
}

/**
 * @brief Función principal que ejecuta los escenarios de prueba exigidos.
 * Realiza comprobaciones tanto de la estructura ListaEnlazada como del funcionamiento global de MediExpress.
 * @return 0 indicando ejecución exitosa.
 */
int main() {

    // Programa de prueba I
    std::cout << "Programa de prueba I" << std::endl;
    std::cout << "====================" << std::endl;

    ListaEnlazada<int> listaEnteros;

    std::cout << "Ejercicio 1" << std::endl;
    for (int i = 101; i <= 200; ++i)
        listaEnteros.insertaFin(i);
    mostrarListaEnteros(listaEnteros);

    std::cout << std::endl << "Ejercicio 2" << std::endl;
    for (int i = 98; i >=1; --i)
        listaEnteros.insertaInicio(i);
    mostrarListaEnteros(listaEnteros);

    std::cout << std::endl << "Ejercicio 3" << std::endl;
    Iterador<int> iterador = listaEnteros.iterador();
    int cien = 100;

    bool pos = false;
    while (!pos) {
        if (iterador.dato() != 101) {
            iterador.siguiente();
        } else {
            listaEnteros.insertaDelante(iterador, cien);
            pos = true;
        }
    }
    mostrarListaEnteros(listaEnteros);

    std::cout << std::endl << "Ejercicio 4" << std::endl;
    Iterador<int> iterador2 = listaEnteros.iterador();
    int noventaNueve = 99;

    pos = false;
    while (!pos) {
        if (iterador2.dato() != 98) {
            iterador2.siguiente();
        } else {
            listaEnteros.insertaDetras(iterador2, noventaNueve);
            pos = true;
        }
    }
    mostrarListaEnteros(listaEnteros);

    std::cout << std::endl << "Ejercicio 5" << std::endl;
    std::cout << "====================" << std::endl;
    for (unsigned int i = 0; i < 10; ++i) {
        listaEnteros.borraInicio();
        listaEnteros.borraFinal();
    }
    mostrarListaEnteros(listaEnteros);

    std::cout << std::endl << "Ejercicio 6" << std::endl;
    std::cout << "====================" << std::endl;
    Iterador<int> iterador3 = listaEnteros.iterador();
    while (!iterador3.fin()) {
        iterador2 = iterador3;
        iterador3.siguiente();

        if ((iterador2.dato() % 10) == 0)
            listaEnteros.borra(iterador2);
    }
    mostrarListaEnteros(listaEnteros);
    std::cout << "====================" << std::endl << std::endl;

    // Programa de prueba II
    std::cout << "Programa de prueba II" << std::endl;
    std::cout << "====================" << std::endl;
    try {
        MediExpress mediExpress("../pa_medicamentos.csv", "../labo.csv");
        std::cout << std::endl << "Primeros 10 laboratorios ordenados" << std::endl;
        std::cout << "====================" << std::endl;
        mediExpress.mostrarLaboratorios(10);
        std::cout << "====================" << std::endl << std::endl;

        std::cout << "Enlazar medicamentos y laboratorios" << std::endl;
        std::cout << "====================" << std::endl;
        mediExpress.mostrarMedicamentos(10);
        std::cout << "====================" << std::endl << std::endl;

        std::cout << "Laboratorios Granada y provincia" << std::endl;
        std::cout << "====================" << std::endl;
        VDinamico<Laboratorio*> labsGranada = mediExpress.buscarLabCiudad("Granada");
        for (unsigned int i = 0; i < labsGranada.tamLog(); ++i) {
            std::cout << (i+1) << "- ";
            labsGranada[i]->mostrar();
        }
        std::cout << "====================" << std::endl << std::endl;

        std::cout << "Laboratorios Jaen" << std::endl;
        std::cout << "====================" << std::endl;
        VDinamico<Laboratorio*> labsJaen = mediExpress.buscarLabCiudad("Jaen");
        std::cout << "Hay " << labsJaen.tamLog() << " laboratorios en Jaen" << std::endl;

        std::cout << "====================" << std::endl << std::endl;

        std::cout << "Laboratorios Madrid" << std::endl;
        std::cout << "====================" << std::endl;
        VDinamico<Laboratorio*> labsMadrid = mediExpress.buscarLabCiudad("Madrid");
        std::cout << "Hay un total de " << labsMadrid.tamLog() << " laboratorios en Madrid. Los 10 primeros son:" <<
            std::endl;
        for (unsigned int i = 0; i < 10; ++i) {
            std::cout << (i+1) << "- ";
            labsMadrid[i]->mostrar();
        }
        std::cout << "====================" << std::endl << std::endl;

        std::cout << "Laboratorios que suministran ACEITE" << std::endl;
        std::cout << "====================" << std::endl;
        VDinamico<PaMedicamento*> medsAceite = mediExpress.buscarCompuesto("ACEITE");
        VDinamico<int> ids;
        unsigned int cont = 1;
        bool encontrado = false;
        for (unsigned int i = 0; i < medsAceite.tamLog(); ++i) {
            for (unsigned int j = 0; j < ids.tamLog(); ++j) {
                if (medsAceite[i]->getLaboratorio()->getId() == ids[j]) {
                    encontrado = true;
                    break;
                }
            }
            if (!encontrado) {
                std::cout << cont << "- ";
                medsAceite[i]->mostrar();
                ids.insertar(medsAceite[i]->getLaboratorio()->getId());
                cont++;
            }
            encontrado = false;
        }
        std::cout << "====================" << std::endl << std::endl;

        std::cout << "Asignar 152 laboratorios de Madrid" << std::endl;
        std::cout << "====================" << std::endl;
        VDinamico<PaMedicamento *> medsSinLab = mediExpress.getMedicamSinLab();
        for (unsigned int i = 0; i < medsSinLab.tamLog(); ++i) {
            medsSinLab[i]->servidoPor(labsMadrid[i]);
            std::cout << i + 1 << "- ";
            medsSinLab[i]->mostrar();
        }
        std::cout << "====================" << std::endl << std::endl;

        std::cout << "Eliminar laboratorios de Bruselas (parejas)" << std::endl;
        std::cout << "====================" << std::endl;
        std::cout << "Antes de borrar, hay " << mediExpress.getNumLaboratorios() << " laboratorios." << std::endl;
        std::cout << "En Bruselas hay " << mediExpress.buscarLabCiudad("Bruselas").tamLog() << " laboratorios."
            << std::endl;
        mediExpress.borrarLaboratorio("Bruselas");
        std::cout << "El total de laboratorios restantes es: " << mediExpress.getNumLaboratorios() << std::endl;
        std::cout << "====================" << std::endl << std::endl;

    } catch (const std::ios_base::failure& e) {
        std:: cout << "Excepcion: " << e.what() << std::endl;
    }

    return 0;
}
