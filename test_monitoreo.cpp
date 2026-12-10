#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <cmath>

// Inclusión de los módulos finales del proyecto
#include "Sensores.cpp"
#include "Lectura.cpp"
#include "Alerta.cpp"
#include "Historial.cpp"
#include "Predicciones.cpp"

using namespace std;

// Función auxiliar para comparar números decimales (double)
bool sonIguales(double a, double b, double tolerancia = 0.001) {
    return fabs(a - b) < tolerancia;
}

// 1. PRUEBAS DE SENSORES (CP-01 a CP-06: Válidos, Negativos, Fuera de Rango y Polimorfismo)
void probarSensores() {
    cout << "\n--- [PRUEBA 1] SENSORES, UMBRALES Y POLIMORFISMO ---" << endl;

    // CP-01 y CP-02: SensorPH (Rango válido: 6.50 a 8.50)
    SensorPH sPH("PH-01", "Tanque Principal");
    assert(sPH.obtenerId() == "PH-01");
    assert(sPH.obtenerTipo() == "pH");
    assert(sonIguales(sPH.obtenerLimite(), 8.50));

    sPH.medir(7.30); // Válido
    assert(sPH.validar() == true);
    sPH.leerDato();

    sPH.medir(-1.50); // Negativo
    assert(sPH.validar() == false);
    sPH.medir(5.00);  // Fuera de rango inferior (< 6.50)
    assert(sPH.validar() == false);
    sPH.medir(9.20);  // Fuera de rango superior (> 8.50)
    assert(sPH.validar() == false);
    sPH.medir(15.00); // Fuera de escala física (> 14.00)
    assert(sPH.validar() == false);

    // CP-03: SensorSTD (Rango válido: 0.00 a 600.00 ppm)
    SensorSTD sSTD("STD-01", "Tanque Principal");
    sSTD.medir(350.00); // Válido
    assert(sSTD.validar() == true);
    sSTD.leerDato();

    sSTD.medir(-10.00); // Negativo
    assert(sSTD.validar() == false);
    sSTD.medir(800.00); // Fuera de rango (> 600.00)
    assert(sSTD.validar() == false);

    // CP-04: SensorTurbidez (Rango válido: 0.00 a 4.00 NTU)
    SensorTurbidez sTurb("TURB-01", "Tanque Principal");
    sTurb.medir(2.50); // Válido
    assert(sTurb.validar() == true);
    sTurb.leerDato();

    sTurb.medir(-0.50); // Negativo
    assert(sTurb.validar() == false);
    sTurb.medir(4.10);  // Fuera de rango (> 4.00)
    assert(sTurb.validar() == false);

    // CP-05: SensorCloro (Rango válido: 0.20 a 1.50 mg/L)
    SensorCloro sCloro("CL-01", "Tanque Principal");
    sCloro.medir(0.80); // Válido
    assert(sCloro.validar() == true);
    sCloro.leerDato();

    sCloro.medir(-0.20); // Negativo
    assert(sCloro.validar() == false);
    sCloro.medir(0.10);  // Bajo límite (< 0.20)
    assert(sCloro.validar() == false);
    sCloro.medir(2.00);  // Sobre límite (> 1.50)
    assert(sCloro.validar() == false);

    // CP-06: Polimorfismo con arreglo de punteros base Sensor*
    Sensor* sensores[2];
    sensores[0] = new SensorPH("PH-02", "Linea 2");
    sensores[1] = new SensorSTD("STD-02", "Linea 2");
    assert(sensores[0]->obtenerTipo() == "pH");
    assert(sensores[1]->obtenerTipo() == "STD");
    delete sensores[0];
    delete sensores[1];

    cout << "[OK] Todas las pruebas de Sensores y Polimorfismo pasaron exitosamente." << endl;
}

// 2. PRUEBAS DE LECTURAS E HISTORIAL (CP-07)
void probarLecturasYHistorial() {
    cout << "\n--- [PRUEBA 2] LECTURAS E HISTORIAL ---" << endl;
    Historial hist;
    assert(hist.obtenerTotal() == 0);
    hist.consultarHistorial();

    Lectura l1("L-001", "PH-01", 7.10, "2026-12-05 22:30:00");
    Lectura l2("L-002", "STD-01", 320.0, "2026-12-05 22:31:00");
    Lectura l3("L-003", "PH-01", 7.30, "2026-12-05 22:33:10");

    l1.guardarLectura();
    hist.agregarLectura(l1);
    hist.agregarLectura(l2);
    hist.agregarLectura(l3);

    assert(hist.obtenerTotal() == 3);
    Historial filtrado = hist.filtrarPorSensor("PH-01");
    assert(filtrado.obtenerTotal() == 2);
    hist.consultarHistorial();

    cout << "[OK] Todas las pruebas de Lecturas e Historial pasaron exitosamente." << endl;
}

// 3. PRUEBAS DE ALERTAS (CP-08)
void probarAlertas() {
    cout << "\n--- [PRUEBA 3] ALERTAS ---" << endl;
    Alerta alerta("A-001", "Sensor STD-01 (STD) fuera de rango: 800.00 (permitido: 0.00 - 600.00)", "2026-12-05 22:35:00");
    alerta.generarAlerta();
    alerta.enviarNotificacion();
    cout << "[OK] Todas las pruebas de Alertas pasaron exitosamente." << endl;
}

// 4. PRUEBAS DE PREDICCIONES (CP-09)
void probarPredicciones() {
    cout << "\n--- [PRUEBA 4] PREDICCIONES ---" << endl;
    Predicciones pred;
    assert(pred.obtenerAlgoritmo() == "Promedio de las ultimas 3 lecturas");

    // Caso 4.1: Historial vacío (Turbidez: min = 0.0, max = 4.0)
    Historial histVacio;
    assert(pred.predecirCalidad(histVacio, 0.0, 4.0) == "SIN DATOS: aun no hay lecturas registradas");
    assert(sonIguales(pred.obtenerResultadoEstimado(), 0.0));

    // Caso 4.2: Calidad BUENA (Promedio <= 90% del rango)
    Historial histBueno;
    histBueno.agregarLectura(Lectura("L1", "TURB-01", 1.0, "10:00"));
    histBueno.agregarLectura(Lectura("L2", "TURB-01", 2.0, "10:05"));
    assert(sonIguales(pred.calcularTendencia(histBueno), 1.5));
    assert(pred.predecirCalidad(histBueno, 0.0, 4.0) == "BUENA: dentro del rango seguro");

    // Caso 4.3: Calidad EN RIESGO (>= limiteMaximo - margen)
    Historial histRiesgo;
    histRiesgo.agregarLectura(Lectura("L1", "TURB-01", 1.0, "10:00")); // Se ignora (solo últimas 3)
    histRiesgo.agregarLectura(Lectura("L2", "TURB-01", 3.6, "10:05"));
    histRiesgo.agregarLectura(Lectura("L3", "TURB-01", 3.8, "10:10"));
    histRiesgo.agregarLectura(Lectura("L4", "TURB-01", 3.7, "10:15"));
    assert(sonIguales(pred.calcularTendencia(histRiesgo), 3.7));
    assert(pred.predecirCalidad(histRiesgo, 0.0, 4.0) == "EN RIESGO: se esta acercando al limite maximo");

    // Caso 4.4: Calidad MALA (> limiteMaximo)
    Historial histMalo;
    histMalo.agregarLectura(Lectura("L1", "TURB-01", 4.2, "10:20"));
    histMalo.agregarLectura(Lectura("L2", "TURB-01", 4.5, "10:25"));
    histMalo.agregarLectura(Lectura("L3", "TURB-01", 4.8, "10:30"));
    assert(sonIguales(pred.calcularTendencia(histMalo), 4.5));
    assert(pred.predecirCalidad(histMalo, 0.0, 4.0) == "MALA: se espera que salga del rango seguro");

    cout << "[OK] Todas las pruebas de Predicciones pasaron exitosamente." << endl;
}

// 5. PRUEBA DE FLUJO INTEGRADO COMPLETO
void probarFlujoIntegrado() {
    cout << "\n--- [PRUEBA 5] FLUJO INTEGRADO DEL SISTEMA ---" << endl;
    SensorCloro cloro("CL-01", "Tanque Principal");
    Historial historialGeneral;
    Predicciones motorPrediccion;

    double medicionesSimuladas[] = {0.50, 1.20, 1.80}; // La tercera supera el límite de 1.50
    for (int i = 0; i < 3; i++) {
        double val = cloro.medir(medicionesSimuladas[i]);
        cloro.leerDato();
        Lectura reg("LEC-" + to_string(i + 1), cloro.obtenerId(), val, "2026-12-05 22:4" + to_string(i) + ":00");
        reg.guardarLectura();
        historialGeneral.agregarLectura(reg);

        if (!cloro.validar()) {
            Alerta alerta("ALT-" + to_string(i + 1), "Cloro fuera de rango seguro: " + to_string(val), reg.obtenerFechaHora());
            alerta.generarAlerta();
            alerta.enviarNotificacion();
        }
    }

    // Rango válido de SensorCloro: 0.20 a 1.50 mg/L
    string estadoFuturo = motorPrediccion.predecirCalidad(historialGeneral, 0.20, cloro.obtenerLimite());
    cout << "Diagnostico de tendencia: " << estadoFuturo
         << " (Estimado: " << motorPrediccion.obtenerResultadoEstimado() << ")" << endl;

    assert(historialGeneral.obtenerTotal() == 3);
    cout << "[OK] Flujo integrado validado correctamente." << endl;
}

int main() {
    cout << "===============================================================" << endl;
    cout << "  SUITE DE PRUEBAS AUTOMATIZADAS - MONITOREO CALIDAD DEL AGUA  " << endl;
    cout << "===============================================================" << endl;

    probarSensores();
    probarLecturasYHistorial();
    probarAlertas();
    probarPredicciones();
    probarFlujoIntegrado();

    cout << "\n===============================================================" << endl;
    cout << "  RESULTADO FINAL: 100% DE LAS PRUEBAS APROBADAS               " << endl;
    cout << "===============================================================" << endl;
    return 0;
}