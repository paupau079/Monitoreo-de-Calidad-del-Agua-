#ifndef SENSORES_CPP
#define SENSORES_CPP

#include <iostream>
#include <string>
using namespace std;

class Sensor {
protected:
    string idSensor;
    string tipo;
    string ubicacion;

public:
    Sensor(string idSensor = "", string tipo = "", string ubicacion = "") {
        this->idSensor = idSensor;
        this->tipo = tipo;
        this->ubicacion = ubicacion;
    }

    virtual ~Sensor() {}

    string obtenerId() {
        return this->idSensor;
    }

    string obtenerTipo() {
        return this->tipo;
    }

    string obtenerEstado() {
        return this->idSensor + " - " + this->tipo + " - " + this->ubicacion;
    }

    virtual void leerDato() {
        cout << "Leyendo datos del sensor " << this->idSensor << endl;
    }

    virtual double medir(double valorMedido) = 0;
    virtual bool validar() = 0;
    virtual double obtenerLimiteMinimo() = 0;
    virtual double obtenerLimite() = 0;
};


class SensorPH : public Sensor {
private:
    double nivelPH;
    double rangoSeguro;

public:
    SensorPH(string idSensor, string ubicacion, double rangoSeguro = 8.5) {
        this->idSensor = idSensor;
        this->tipo = "pH";
        this->ubicacion = ubicacion;
        this->nivelPH = 7.0;
        this->rangoSeguro = rangoSeguro;
    }

    double medir(double valorMedido) override {
        this->nivelPH = valorMedido;
        return this->nivelPH;
    }

    bool validar() override {
        if (this->nivelPH < 0.0 || this->nivelPH > 14.0) {
            return false;
        }
        if (this->nivelPH < 6.5) {
            return false;
        }
        if (this->nivelPH > this->rangoSeguro) {
            return false;
        }
        return true;
    }

    double obtenerLimiteMinimo() override {
        return 6.5;
    }

    double obtenerLimite() override {
        return this->rangoSeguro;
    }

    void leerDato() override {
        cout << "Sensor " << this->idSensor << " (" << this->tipo << ") en "
             << this->ubicacion << " -> Valor: " << this->nivelPH << " pH" << endl;
    }
};


class SensorSTD : public Sensor {
private:
    double ppm;
    double limitePPM;

public:
    SensorSTD(string idSensor, string ubicacion, double limitePPM = 600.0) {
        this->idSensor = idSensor;
        this->tipo = "STD";
        this->ubicacion = ubicacion;
        this->ppm = 0.0;
        this->limitePPM = limitePPM;
    }

    double medir(double valorMedido) override {
        this->ppm = valorMedido;
        return this->ppm;
    }

    bool validar() override {
        if (this->ppm < 0.0) {
            return false;
        }
        if (this->ppm > this->limitePPM) {
            return false;
        }
        return true;
    }

    double obtenerLimiteMinimo() override {
        return 0.0;
    }

    double obtenerLimite() override {
        return this->limitePPM;
    }

    void leerDato() override {
        cout << "Sensor " << this->idSensor << " (" << this->tipo << ") en "
             << this->ubicacion << " -> Valor: " << this->ppm << " ppm" << endl;
    }
};


class SensorTurbidez : public Sensor {
private:
    double nivelNTU;
    double limiteNTU;

public:
    SensorTurbidez(string idSensor, string ubicacion, double limiteNTU = 4.0) {
        this->idSensor = idSensor;
        this->tipo = "Turbidez";
        this->ubicacion = ubicacion;
        this->nivelNTU = 0.0;
        this->limiteNTU = limiteNTU;
    }

    double medir(double valorMedido) override {
        this->nivelNTU = valorMedido;
        return this->nivelNTU;
    }

    bool validar() override {
        if (this->nivelNTU < 0.0) {
            return false;
        }
        if (this->nivelNTU > this->limiteNTU) {
            return false;
        }
        return true;
    }

    double obtenerLimiteMinimo() override {
        return 0.0;
    }

    double obtenerLimite() override {
        return this->limiteNTU;
    }

    void leerDato() override {
        cout << "Sensor " << this->idSensor << " (" << this->tipo << ") en "
             << this->ubicacion << " -> Valor: " << this->nivelNTU << " NTU" << endl;
    }
};

class SensorCloro : public Sensor {
private:
    double nivelCloro;
    double limiteCloro;

public:
    SensorCloro(string idSensor, string ubicacion, double limiteCloro = 1.5) {
        this->idSensor = idSensor;
        this->tipo = "Cloro";
        this->ubicacion = ubicacion;
        this->nivelCloro = 0.0;
        this->limiteCloro = limiteCloro;
    }

    double medir(double valorMedido) override {
        this->nivelCloro = valorMedido;
        return this->nivelCloro;
    }

    bool validar() override {
        if (this->nivelCloro < 0.2) {
            return false;
        }
        if (this->nivelCloro > this->limiteCloro) {
            return false;
        }
        return true;
    }

    double obtenerLimiteMinimo() override {
        return 0.2;
    }

    double obtenerLimite() override {
        return this->limiteCloro;
    }

    void leerDato() override {
        cout << "Sensor " << this->idSensor << " (" << this->tipo << ") en "
             << this->ubicacion << " -> Valor: " << this->nivelCloro << " mg/L" << endl;
    }
};

#endif