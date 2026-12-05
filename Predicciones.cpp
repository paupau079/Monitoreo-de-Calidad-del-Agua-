#ifndef PREDICCIONES_CPP
#define PREDICCIONES_CPP

#include <string>
#include "Historial.cpp"
using namespace std;

class Predicciones {
private:
    string algoritmo;
    double resultadoEstimado;

public:
    Predicciones(string algoritmo = "Promedio de las ultimas 3 lecturas") {
        this->algoritmo = algoritmo;
        this->resultadoEstimado = 0.0;
    }

    string obtenerAlgoritmo() {
        return this->algoritmo;
    }

    double obtenerResultadoEstimado() {
        return this->resultadoEstimado;
    }

    double calcularTendencia(Historial historial) {
        int total = historial.obtenerTotal();
        int inicio = total - 3;
        if (inicio < 0) {
            inicio = 0;
        }

        double suma = 0.0;
        int cantidad = 0;
        for (int i = inicio; i < total; i++) {
            suma = suma + historial.obtenerLectura(i).obtenerValor();
            cantidad = cantidad + 1;
        }

        if (cantidad == 0) {
            this->resultadoEstimado = 0.0;
        } else {
            this->resultadoEstimado = suma / cantidad;
        }
        return this->resultadoEstimado;
    }

    string predecirCalidad(Historial historial, double limiteMinimo, double limiteMaximo) {
        if (historial.obtenerTotal() == 0) {
            this->resultadoEstimado = 0.0;
            return "SIN DATOS: aun no hay lecturas registradas";
        }

        double estimado = this->calcularTendencia(historial);
        double margen = (limiteMaximo - limiteMinimo) * 0.1;

        if (estimado < limiteMinimo || estimado > limiteMaximo) {
            return "MALA: se espera que salga del rango seguro";
        }
        if (estimado >= limiteMaximo - margen) {
            return "EN RIESGO: se esta acercando al limite maximo";
        }
        if (limiteMinimo > 0.0 && estimado <= limiteMinimo + margen) {
            return "EN RIESGO: se esta acercando al limite minimo";
        }
        return "BUENA: dentro del rango seguro";
    }
};

#endif