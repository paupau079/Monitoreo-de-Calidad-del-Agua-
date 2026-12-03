#ifndef HISTORIAL_CPP
#define HISTORIAL_CPP

#include <iostream>
#include <string>
#include <vector>
#include "Lectura.cpp"
using namespace std;

class Historial {
private:
    vector<Lectura> listaLecturas;
    int totalRegistros;

public:
    Historial() {
        this->totalRegistros = 0;
    }

    void agregarLectura(Lectura lectura) {
        this->listaLecturas.push_back(lectura);
        this->totalRegistros = this->totalRegistros + 1;
    }

    int obtenerTotal() {
        return this->totalRegistros;
    }

    Lectura obtenerLectura(int posicion) {
        return this->listaLecturas[posicion];
    }

    Historial filtrarPorSensor(string idSensor) {
        Historial historialSensor;
        for (int i = 0; i < this->totalRegistros; i++) {
            if (this->listaLecturas[i].obtenerIdSensor() == idSensor) {
                historialSensor.agregarLectura(this->listaLecturas[i]);
            }
        }
        return historialSensor;
    }

    void consultarHistorial() {
        cout << "HISTORIAL DE LECTURAS" << endl;
        cout << "Total de registros: " << this->totalRegistros << endl;
        if (this->totalRegistros == 0) {
            cout << "No hay lecturas registradas todavia." << endl;
            return;
        }
        for (int i = 0; i < this->totalRegistros; i++) {
            this->listaLecturas[i].mostrarLectura();
        }
    }
};

#endif