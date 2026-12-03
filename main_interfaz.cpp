#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include "Sensores.cpp"
#include "Lectura.cpp"
#include "Alerta.cpp"
#include "Historial.cpp"
#include "Predicciones.cpp"

using namespace std;

namespace {

    void limpiarBuffer() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int leerEntero(const string& mensaje, int minimo, int maximo) {
        int valor = 0;
        while (true) {
            cout << mensaje;
            if (cin >> valor && valor >= minimo && valor <= maximo) {
                limpiarBuffer();
                return valor;
            }
            cout << "Entrada invalida. Ingresa un numero entre " << minimo << " y " << maximo << ".\n";
            limpiarBuffer();
        }
    }

    double leerDouble(const string& mensaje) {
        double valor = 0.0;
        while (true) {
            cout << mensaje;
            if (cin >> valor) {
                limpiarBuffer();
                return valor;
            }
            cout << "Valor numerico invalido. Intenta de nuevo.\n";
            limpiarBuffer();
        }
    }

    string leerTexto(const string& mensaje, const string& valorPorDefecto) {
        string texto;
        cout << mensaje;
        getline(cin, texto);
        return texto.empty() ? valorPorDefecto : texto;
    }

    void mostrarCatalogoSensores(const vector<Sensor*>& sensores) {
        cout << "\n--- Sensores registrados ---\n";
        for (size_t i = 0; i < sensores.size(); i++) {
            cout << "  " << (i + 1) << ". " << sensores[i]->obtenerEstado()
                << " | Limite max: " << sensores[i]->obtenerLimite() << "\n";
        }
    }

    size_t seleccionarIndiceSensor(const vector<Sensor*>& sensores) {
        mostrarCatalogoSensores(sensores);
        int opcion = leerEntero("Selecciona un sensor: ", 1, static_cast<int>(sensores.size()));
        return static_cast<size_t>(opcion - 1);
    }

    void registrarLecturaYValidar(
        const vector<Sensor*>& sensores,
        Historial& historial,
        int& contadorLecturas,
        int& contadorAlertas
    ) {
        size_t idx = seleccionarIndiceSensor(sensores);
        Sensor* sensor = sensores[idx];

        double valorIngresado = leerDouble("Ingresa el valor medido para " + sensor->obtenerId() + ": ");
        string fecha = leerTexto("Fecha y hora (Enter para usar '2026-12-03 14:46'): ", "2026-12-03 14:46");

        double valorMedido = sensor->medir(valorIngresado);
        cout << "\n--- Resultado de medicion ---\n";
        sensor->leerDato();

        string idLectura = "LEC-" + to_string(contadorLecturas++);
        Lectura lectura(idLectura, sensor->obtenerId(), valorMedido, fecha);
        historial.agregarLectura(lectura);
        cout << "Lectura guardada en historial (" << idLectura << ").\n";

        if (!sensor->validar()) {
            string idAlerta = "ALT-" + to_string(contadorAlertas++);
            string detalle = "Parametro fuera de rango en " + sensor->obtenerId() +
                " (" + sensor->obtenerTipo() + ") con valor " +
                to_string(valorMedido) + " (limite max: " +
                to_string(sensor->obtenerLimite()) + ")";
            cout << "\n[!] Validacion fallida: generando alerta...\n";
            Alerta alerta(idAlerta, detalle, fecha);
            alerta.generarAlerta();
            alerta.enviarNotificacion();
        }
        else {
            cout << "[OK] Parametro dentro del rango valido.\n";
        }
    }

    void consultarHistorialMenu(const vector<Sensor*>& sensores, Historial& historial) {
        cout << "\n--- Consulta de historial ---\n";
        cout << "  1. Ver todo el historial\n";
        cout << "  2. Filtrar por sensor\n";
        int sub = leerEntero("Elige una opcion: ", 1, 2);

        cout << "\n";
        if (sub == 1) {
            historial.consultarHistorial();
        }
        else {
            size_t idx = seleccionarIndiceSensor(sensores);
            Historial filtrado = historial.filtrarPorSensor(sensores[idx]->obtenerId());
            cout << "\n";
            filtrado.consultarHistorial();
        }
    }

    void calcularPrediccionMenu(const vector<Sensor*>& sensores, Historial& historial, Predicciones& predictor) {
        size_t idx = seleccionarIndiceSensor(sensores);
        Sensor* sensor = sensores[idx];

        Historial historialSensor = historial.filtrarPorSensor(sensor->obtenerId());
        double limite = sensor->obtenerLimite();
        string estadoPredicho = predictor.predecirCalidad(historialSensor, limite);

        cout << "\n--- Prediccion de calidad ---\n";
        cout << "Sensor: " << sensor->obtenerEstado() << "\n";
        cout << "Algoritmo: " << predictor.obtenerAlgoritmo() << "\n";
        cout << "Limite de referencia: " << limite << "\n";
        cout << "Tendencia estimada: " << predictor.obtenerResultadoEstimado() << "\n";
        cout << "Diagnostico: " << estadoPredicho << "\n";
    }

    void liberarSensores(vector<Sensor*>& sensores) {
        for (Sensor* sensor : sensores) {
            delete sensor;
        }
        sensores.clear();
    }

} // namespace

int main() {
    vector<Sensor*> sensores;
    sensores.push_back(new SensorPH("S-PH-01", "Tanque Principal", 8.5));
    sensores.push_back(new SensorSTD("S-STD-01", "Captacion", 600.0));
    sensores.push_back(new SensorTurbidez("S-TUR-01", "Salida de Filtro", 4.0));
    sensores.push_back(new SensorCloro("S-CLO-01", "Cisterna Distribucion", 1.5));

    Historial historial;
    Predicciones predictor;
    int contadorLecturas = 1;
    int contadorAlertas = 1;
    int opcion = -1;

    while (opcion != 0) {
        cout << "\n==============================================\n";
        cout << "   SISTEMA DE MONITOREO DE CALIDAD DEL AGUA\n";
        cout << "==============================================\n";
        cout << "  1. Registrar lectura y validar parametro\n";
        cout << "  2. Ver historial (completo o por sensor)\n";
        cout << "  3. Calcular tendencia y prediccion\n";
        cout << "  4. Ver sensores registrados\n";
        cout << "  0. Salir\n";

        opcion = leerEntero("Selecciona una opcion: ", 0, 4);

        switch (opcion) {
        case 1:
            registrarLecturaYValidar(sensores, historial, contadorLecturas, contadorAlertas);
            break;
        case 2:
            consultarHistorialMenu(sensores, historial);
            break;
        case 3:
            calcularPrediccionMenu(sensores, historial, predictor);
            break;
        case 4:
            mostrarCatalogoSensores(sensores);
            break;
        case 0:
            cout << "Liberando memoria y cerrando el programa...\n";
            break;
        }
    }

    liberarSensores(sensores);
    return 0;
}