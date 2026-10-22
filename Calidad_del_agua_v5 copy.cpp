#include <iostream>
#include <string>
#include <vector>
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

    string obtenerEstado() {
        return this->idSensor + this->tipo  + this->ubicacion;
    }

    void leerDato() {
        cout << "Leyendo datos del sensor " << this->idSensor << endl;
    }
};

// Subclases que heredan de Sensor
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

    double medirPH(double valorMedido) {
        this->nivelPH = valorMedido;
        return this->nivelPH;
    }

    bool validarPH() {
        if (this->nivelPH < 6.5) {
            return false;
        }
        if (this->nivelPH > this->rangoSeguro) {
            return false;
        }
        return true;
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

    double medirSTD(double valorMedido) {
        this->ppm = valorMedido;
        return this->ppm;
    }

    bool validarSTD() {
        if (this->ppm > this->limitePPM) {
            return false;
        }
        return true;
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

    double medirTurbidez(double valorMedido) {
        this->nivelNTU = valorMedido;
        return this->nivelNTU;
    }

    bool validarTurbidez() {
        if (this->nivelNTU > this->limiteNTU) {
            return false;
        }
        return true;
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

    double medirCloro(double valorMedido) {
        this->nivelCloro = valorMedido;
        return this->nivelCloro;
    }

    bool validarCloro() {
        if (this->nivelCloro < 0.2) {
            return false;
        }
        if (this->nivelCloro > this->limiteCloro) {
            return false;
        }
        return true;
    }
};

class Lectura {
private:
    string idLectura;
    double valor;
    string fechaHora;

public:
    Lectura(string idLectura, double valor, string fechaHora) {
        this->idLectura = idLectura;
        this->valor = valor;
        this->fechaHora = fechaHora;
    }

    void guardarLectura() {
        cout << "Lectura " << this->idLectura << " guardada" << endl;
    }

    double obtenerValor() {
        return this->valor;
    }

    void mostrarLectura() {
        cout << "ID: " << this->idLectura << endl;
        cout << "Valor: " << this->valor << endl;
        cout << "Fecha: " << this->fechaHora << endl;
    }
};

// Clase Alerta
class Alerta {
private:
    string idAlerta;
    string mensaje;
    string fecha;

public:
    Alerta(string idAlerta, string mensaje, string fecha) {
        this->idAlerta = idAlerta;
        this->mensaje = mensaje;
        this->fecha = fecha;
    }

    void generarAlerta() {
        cout << "ALERTA " << this->idAlerta << endl;
        cout << "Fecha: " << this->fecha << endl;
        cout << "Mensaje: " << this->mensaje << endl;
    }

    void enviarNotificacion() {
        cout << "Notificacion enviada al tecnico de mantenimiento" << endl;
    }
};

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

    void consultarHistorial() {
        cout << "HISTORIAL DE LECTURAS" << endl;
        cout << "Total de registros: " << this->totalRegistros << endl;
        for (int i = 0; i < this->totalRegistros; i++) {
            this->listaLecturas[i].mostrarLectura();
        }
    }
};

class Predicciones {
private:
    string algoritmo;
    double resultadoEstimado;

public:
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

    string predecirCalidad(Historial historial, double limite) {
        double estimado = this->calcularTendencia(historial);

        if (estimado > limite) {
            return "MALA: se espera que pase el limite";
        }
        if (estimado > limite * 0.9) {
            return "EN RIESGO: se esta acercando al limite";
        }
        return "BUENA: dentro del rango seguro";
    }
};

int main() {
    cout << "Prueba de clase base sensor" << endl;
    Sensor sensorGenerico("S-001", " Generico", " Planta Central");
    sensorGenerico.leerDato();
    cout << "Estado actual: " << sensorGenerico.obtenerEstado() << endl << endl;

    cout << "Prueba de subclases de sensores" << endl;
    // Probe Sensor PH
    SensorPH senPH("PH-101", "Tanque Entrada", 8.5);
    senPH.leerDato();
    double phMedido = senPH.medirPH(7.4);
    cout << "Medicion realizada: " << phMedido << endl;
    cout << "Validacion de rango: " << (senPH.validarPH() ? "VALORES CORRECTOS" : "FUERA DE RANGO") << endl << endl;

    // Probe Sensor STD
    SensorSTD senSTD("STD-201", "Tanque Filtrado", 600.0);
    senSTD.leerDato();
    senSTD.medirSTD(650.0); // Supera limite 600
    cout << "Validacion STD (650 ppm): " << (senSTD.validarSTD() ? "DENTRO DE LIMITE" : "ALERTA EXCEDIDO") << endl << endl;

    // Probe Sensor Turbidez
    SensorTurbidez senTurb("TURB-301", "Tanque Salida", 4.0);
    senTurb.medirTurbidez(2.3);
    cout << "Validacion Turbidez (2.3 NTU): " << (senTurb.validarTurbidez() ? "CORRECTO" : "EXCEDIDO") << endl << endl;

    // Probe Sensor Cloro
    SensorCloro senCloro("CL-401", "Tubería Principal", 1.5);
    senCloro.medirCloro(0.1); // Menor al minimo de 0.2
    cout << "Validacion Cloro (0.1 mg/L): " << (senCloro.validarCloro() ? "CORRECTO" : "ALERTA FUERA DE RANGO") << endl << endl;

    cout << "Prueba de registro de lecturas y historial" << endl;
    Lectura l1("L-01", 7.1, "2026-10-22 08:00");
    Lectura l2("L-02", 7.8, "2026-10-22 09:00");
    Lectura l3("L-03", 8.6, "2026-10-22 10:00");

    l1.guardarLectura();
    l2.guardarLectura();
    l3.guardarLectura();
    cout << endl;

    Historial miHistorial;
    miHistorial.agregarLectura(l1);
    miHistorial.agregarLectura(l2);
    miHistorial.agregarLectura(l3);

    miHistorial.consultarHistorial();
    cout << endl;

    cout << "Prueba de alertas y notificaciones" << endl;
    if (!senPH.validarPH() || !senSTD.validarSTD() || !senCloro.validarCloro()) {
        Alerta alertaRango("ALT-100", "Se detectaron parametros fuera de las especificaciones de seguridad", "2026-10-22 10:05");
        alertaRango.generarAlerta();
        alertaRango.enviarNotificacion();
    }
    cout << endl;

    cout << "Prueba de calculos y predicciones" << endl;
    Predicciones moduloPrediccion;
    double tendenciaCalculada = moduloPrediccion.calcularTendencia(miHistorial);
    cout << "Tendencia promedio calculada: " << tendenciaCalculada << endl;

    string evaluacionCalidad = moduloPrediccion.predecirCalidad(miHistorial, 8.0);
    cout << "Resultado de la prediccion (limite 8.0): " << evaluacionCalidad << endl << endl;

    return 0;
}