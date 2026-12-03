#ifndef ALERTA_CPP
#define ALERTA_CPP

#include <iostream>
#include <string>
using namespace std;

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

    string obtenerIdAlerta() {
        return this->idAlerta;
    }

    string obtenerMensaje() {
        return this->mensaje;
    }

    string obtenerFecha() {
        return this->fecha;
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

#endif