#ifndef LECTURA_CPP
#define LECTURA_CPP

#include <iostream>
#include <string>
using namespace std;

class Lectura {
private:
    string idLectura;
    string idSensor;
    double valor;
    string fechaHora;

public:
    Lectura(string idLectura, string idSensor, double valor, string fechaHora) {
        this->idLectura = idLectura;
        this->idSensor = idSensor;
        this->valor = valor;
        this->fechaHora = fechaHora;
    }

    void guardarLectura() {
        cout << "Lectura " << this->idLectura << " guardada" << endl;
    }

    string obtenerIdLectura() {
        return this->idLectura;
    }

    string obtenerIdSensor() {
        return this->idSensor;
    }

    double obtenerValor() {
        return this->valor;
    }

    string obtenerFechaHora() {
        return this->fechaHora;
    }

    void mostrarLectura() {
        cout << "ID: " << this->idLectura << endl;
        cout << "Sensor: " << this->idSensor << endl;
        cout << "Valor: " << this->valor << endl;
        cout << "Fecha: " << this->fechaHora << endl;
    }
};

#endif