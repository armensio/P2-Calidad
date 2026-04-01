#include <fstream>
#include <sstream>
#include <iostream>
#include "MediExpress.h"

void MediExpress::leerMedicamentos(const std::string &ruta_meds) {
    std::ifstream is;
    std::stringstream columnas;
    std::string fila;

    std::string id_number = "";
    std::string id_alpha="";
    std::string nombre="";

    is.open(ruta_meds); 
    if ( is.good() ) {
        clock_t t_ini = clock();

        while ( getline(is, fila ) ) {
            if (fila!="") {
                columnas.str(fila);
                getline(columnas, id_number, ';');
                getline(columnas, id_alpha,';');
                getline(columnas, nombre,';');

                fila="";
                columnas.clear();

                PaMedicamento med(std::stoi(id_number), id_alpha, nombre);
                medicamentos.insertar(med);
            }
        }
        is.close();

        std::cout << "Medicamentos leidos: " << medicamentos.tamLog() << std::endl;
        // CORRECCIÓN: Cast explícito a float para evitar pérdida de precisión
        std::cout << "Tiempo de lectura: " << (static_cast<float>(clock() - t_ini) / CLOCKS_PER_SEC) << " segs." << std::endl;
    } else {
        throw std::ios_base::failure("Error al abrir el archivo de medicamentos: " + ruta_meds);
    }
}

void MediExpress::leerLaboratorios(const std::string &ruta_labs) {
    std::ifstream is;
    std::stringstream columnas;
    std::string fila;

    std::string id = "";
    std::string nombreLab = "";
    std::string direccion="";
    std::string codPostal="";
    std::string localidad="";

    unsigned int contMed = 0;

    is.open(ruta_labs);
    if ( is.good() ) {
        clock_t t_ini = clock();

        while ( getline(is, fila ) ) {
            if (fila!="") {
                columnas.str(fila);
                getline(columnas, id, ';');
                getline(columnas, nombreLab,';');
                getline(columnas, direccion,';');
                getline(columnas, codPostal,';');
                getline(columnas, localidad,';');

                fila="";
                columnas.clear();

                Laboratorio lab(std::stoi(id), nombreLab, direccion, codPostal, localidad);
                Laboratorio* labPtr;

                if (laboratorios.tam() == 0 || lab < laboratorios.inicio()) {
                    laboratorios.insertaInicio(lab);
                    labPtr = &laboratorios.inicio();
                } else {
                    Iterador<Laboratorio> it = laboratorios.iterador();
                    while (it.getNodo()->sig != nullptr && it.getNodo()->sig->dato < lab)
                        it.siguiente();

                    laboratorios.insertaDetras(it, lab);
                    it.siguiente();
                    labPtr = &it.dato();
                }

                for (unsigned int i = 0; i < 2 && contMed < medicamentos.tamLog(); ++i, ++contMed)
                    suministrarMed(medicamentos[contMed], labPtr);
            }
        }
        is.close();

        std::cout << "Laboratorios leidos: " << laboratorios.tam() << std::endl;
        // CORRECCIÓN: Cast explícito a float
        std::cout << "Tiempo de lectura: " << (static_cast<float>(clock() - t_ini) / CLOCKS_PER_SEC) << " segs." << std::endl;
    } else {
        throw std::ios_base::failure("Error al abrir el archivo de laboratorios: " + ruta_labs);
    }
}

void MediExpress::mostrarMedicamentos(unsigned int numMeds) {
    for (unsigned int i = 0; i < numMeds; ++i) { // CORRECCIÓN: unsigned int para evitar warning de signo
        medicamentos[i].mostrar();
    }
}

void MediExpress::mostrarLaboratorios(unsigned int numLabs) {
    Iterador<Laboratorio> iterador = laboratorios.iterador();
    for(unsigned int i = 0; i < numLabs; ++i) {
        iterador.dato().mostrar();
        iterador.siguiente();
    }
}

MediExpress::MediExpress(const std::string& ruta_meds, const std::string& ruta_labs) {
    leerMedicamentos(ruta_meds);
    leerLaboratorios(ruta_labs);
}

void MediExpress::suministrarMed(PaMedicamento& pa, Laboratorio* l) {
    if (l == nullptr)
        throw std::invalid_argument("MediExpress::suministrarMed: El laboratorio no puede ser nulo");
    pa.servidoPor(l);
}

Laboratorio *MediExpress::buscarLab(const std::string &nombre) {
    Iterador<Laboratorio> iterador = laboratorios.iterador();
    while(!iterador.fin()) {
        if(iterador.dato().getNombreLab().find(nombre) != std::string::npos)
            return &iterador.dato();
        iterador.siguiente();
    }
    return nullptr;
}

VDinamico<Laboratorio *> MediExpress::buscarLabCiudad(const std::string &ciudad) {
    VDinamico<Laboratorio *> labsCiudad;
    Iterador<Laboratorio> iterador = laboratorios.iterador();
    while(!iterador.fin()) {
        if(iterador.dato().getLocalidad().find(ciudad) != std::string::npos)
            labsCiudad.insertar(&iterador.dato());
        iterador.siguiente();
    }
    return labsCiudad;
}

VDinamico<PaMedicamento *> MediExpress::buscarCompuesto(const std::string &palabra) {
    VDinamico<PaMedicamento*> resultado;

    for (unsigned int i = 0; i < medicamentos.tamLog(); ++i) {
        PaMedicamento* elem = &medicamentos[i];
        if (elem->getNombre().find(palabra) != std::string::npos)
            resultado.insertar(elem);
    }
    return resultado;
}

VDinamico<PaMedicamento *> MediExpress::getMedicamSinLab() {
    VDinamico<PaMedicamento *> medsSinLab;
    for (unsigned int i = 0; i < medicamentos.tamLog(); ++i) {
        if (medicamentos[i].getLaboratorio() == nullptr)
            medsSinLab.insertar(&medicamentos[i]);
    }
    return medsSinLab;
}

// CORRECCIÓN: Eliminado calificador const del tipo de retorno
unsigned int MediExpress::getNumMedicamentos() const {
    return medicamentos.tamLog();
}

// CORRECCIÓN: Eliminado calificador const del tipo de retorno
unsigned int MediExpress::getNumLaboratorios() const {
    return laboratorios.tam();
}

void MediExpress::borrarLaboratorio(const std::string &ciudad) {
    for (unsigned int j = 0; j < medicamentos.tamLog(); ++j) {
        Laboratorio* lab = medicamentos[j].getLaboratorio();
        if(lab != nullptr && lab->getLocalidad().find(ciudad) != std::string::npos)
            medicamentos[j].servidoPor(nullptr);
    }

    Iterador<Laboratorio> it = laboratorios.iterador();
    while (!it.fin()) {
        Iterador<Laboratorio> actual = it;
        it.siguiente();
        if (actual.dato().getLocalidad().find(ciudad) != std::string::npos)
            laboratorios.borra(actual);
    }
}