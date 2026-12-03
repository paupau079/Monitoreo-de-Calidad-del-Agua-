#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <cmath>
#include "Sensores.cpp"
#include "Lectura.cpp"
#include "Alerta.cpp"
#include "Historial.cpp"
#include "Predicciones.cpp"

using namespace std;

// Funcion auxiliar para comparar numeros decimales (double)
bool sonIguales(double a, double b, double tolerancia = 0.001) {
    return fabs(a - b) < tolerancia;
}

// 1. PRUEBAS DE SENSORES (Validos, Negativos, Fuera de Rango)
void probarSensores() {
    cout << "\n--- [PRUEBA 1] SENSORES Y VALIDACIONES ---" << endl;

    // 1.1 SensorPH (Rango valido: 6.5 a 8.5 por defecto)
    SensorPH sPH("S-PH1", "Tanque Principal");
    assert(sPH.obtenerId() == "S-PH1");
    assert(sPH.obtenerTipo() == "pH");
    assert(sonIguales(sPH.obtenerLimite(), 8.5));

    sPH.medir(7.2); // Valido
    assert(sPH.validar() == true);
    sPH.leerDato();

    sPH.medir(-1.5); // Negativo
    assert(sPH.validar() == false);

    sPH.medir(5.0); // Fuera de rango inferior (< 6.5)
    assert(sPH.validar() == false);

    sPH.medir(9.2); // Fuera de rango superior (> 8.5)
    assert(sPH.validar() == false);

    sPH.medir(15.0); // Fuera de escala fisica (> 14.0)
    assert(sPH.validar() == false);

    // 1.2 SensorSTD (Rango valido: 0.0 a 600.0 por defecto)
    SensorSTD sSTD("S-STD1", "Filtro A");
    sSTD.medir(350.0); // Valido
    assert(sSTD.validar() == true);
    sSTD.leerDato();

    sSTD.medir(-10.0); // Negativo
    assert(sSTD.validar() == false);

    sSTD.medir(750.0); // Fuera de rango (> 600.0)
    assert(sSTD.validar() == false);

    // 1.3 SensorTurbidez (Rango valido: 0.0 a 4.0 por defecto)
    SensorTurbidez sTurb("S-TURB1", "Salida");
    sTurb.medir(2.5); // Valido
    assert(sTurb.validar() == true);
    sTurb.leerDato();

    sTurb.medir(-0.5); // Negativo
    assert(sTurb.validar() == false);

    sTurb.medir(4.1); // Fuera de rango (> 4.0)
    assert(sTurb.validar() == false);

    // 1.4 SensorCloro (Rango valido: 0.2 a 1.5 por defecto)
    SensorCloro sCloro("S-CL1", "Cisterna");
    sCloro.medir(0.8); // Valido
    assert(sCloro.validar() == true);
    sCloro.leerDato();

    sCloro.medir(-0.2); // Negativo
    assert(sCloro.validar() == false);

    sCloro.medir(0.1); // Fuera de rango inferior (< 0.2)
    assert(sCloro.validar() == false);

    sCloro.medir(2.0); // Fuera de rango superior (> 1.5)
    assert(sCloro.validar() == false);

    // 1.5 Polimorfismo con punteros a clase base Sensor
    Sensor* arregloSensores[2] = { &sPH, &sSTD };
    assert(arregloSensores[0]->obtenerEstado() == "S-PH1 - pH - Tanque Principal");
    assert(arregloSensores[1]->obtenerTipo() == "STD");

    cout << "[OK] Todas las pruebas de Sensores pasaron exitosamente." << endl;
}

// 2. PRUEBAS DE LECTURAS E HISTORIAL
void probarLecturasYHistorial() {
    cout << "\n--- [PRUEBA 2] LECTURAS E HISTORIAL ---" << endl;

    Historial hist;
    assert(hist.obtenerTotal() == 0);
    hist.consultarHistorial(); // Prueba interfaz con historial vacio

    Lectura l1("L-001", "S-PH1", 7.1, "2026-12-03 08:00");
    Lectura l2("L-002", "S-STD1", 400.0, "2026-12-03 08:05");
    Lectura l3("L-003", "S-PH1", 7.4, "2026-12-03 08:10");

    assert(l1.obtenerIdLectura() == "L-001");
    assert(l1.obtenerIdSensor() == "S-PH1");
    assert(sonIguales(l1.obtenerValor(), 7.1));
    assert(l1.obtenerFechaHora() == "2026-12-03 08:00");
    l1.guardarLectura();

    hist.agregarLectura(l1);
    hist.agregarLectura(l2);
    hist.agregarLectura(l3);

    assert(hist.obtenerTotal() == 3);
    assert(hist.obtenerLectura(1).obtenerIdLectura() == "L-002");

    // Prueba de filtrado por sensor
    Historial histPH = hist.filtrarPorSensor("S-PH1");
    assert(histPH.obtenerTotal() == 2);
    assert(histPH.obtenerLectura(0).obtenerIdLectura() == "L-001");
    assert(histPH.obtenerLectura(1).obtenerIdLectura() == "L-003");

    histPH.consultarHistorial(); // Prueba interfaz con datos filtrados

    cout << "[OK] Todas las pruebas de Lecturas e Historial pasaron exitosamente." << endl;
}

// 3. PRUEBAS DE ALERTAS
void probarAlertas() {
    cout << "\n--- [PRUEBA 3] ALERTAS ---" << endl;

    Alerta alerta1("A-101", "Nivel de pH fuera de rango (9.2)", "2026-12-03 09:00");
    assert(alerta1.obtenerIdAlerta() == "A-101");
    assert(alerta1.obtenerMensaje() == "Nivel de pH fuera de rango (9.2)");
    assert(alerta1.obtenerFecha() == "2026-12-03 09:00");

    alerta1.generarAlerta();
    alerta1.enviarNotificacion();

    cout << "[OK] Todas las pruebas de Alertas pasaron exitosamente." << endl;
}

// 4. PRUEBAS DE PREDICCIONES
void probarPredicciones() {
    cout << "\n--- [PRUEBA 4] PREDICCIONES ---" << endl;

    Predicciones pred;
    assert(pred.obtenerAlgoritmo() == "Promedio de las ultimas 3 lecturas");

    // Caso 4.1: Historial vacio
    Historial histVacio;
    assert(pred.predecirCalidad(histVacio, 4.0) == "SIN DATOS: aun no hay lecturas registradas");
    assert(sonIguales(pred.obtenerResultadoEstimado(), 0.0));

    // Caso 4.2: Calidad BUENA (Promedio <= 90% del limite; limite = 4.0 -> 90% = 3.6)
    Historial histBueno;
    histBueno.agregarLectura(Lectura("L1", "S-TURB1", 1.0, "10:00"));
    histBueno.agregarLectura(Lectura("L2", "S-TURB1", 2.0, "10:05"));
    assert(sonIguales(pred.calcularTendencia(histBueno), 1.5));
    assert(pred.predecirCalidad(histBueno, 4.0) == "BUENA: dentro del rango seguro");

    // Caso 4.3: Calidad EN RIESGO (> 90% del limite, pero <= limite)
    Historial histRiesgo;
    histRiesgo.agregarLectura(Lectura("L1", "S-TURB1", 1.0, "10:00")); // Esta debe ignorarse (solo ultimas 3)
    histRiesgo.agregarLectura(Lectura("L2", "S-TURB1", 3.6, "10:05"));
    histRiesgo.agregarLectura(Lectura("L3", "S-TURB1", 3.8, "10:10"));
    histRiesgo.agregarLectura(Lectura("L4", "S-TURB1", 3.7, "10:15"));
    // Promedio de 3.6, 3.8, 3.7 = 3.7 (esta entre 3.6 y 4.0)
    assert(sonIguales(pred.calcularTendencia(histRiesgo), 3.7));
    assert(pred.predecirCalidad(histRiesgo, 4.0) == "EN RIESGO: se esta acercando al limite");

    // Caso 4.4: Calidad MALA (> limite)
    Historial histMalo;
    histMalo.agregarLectura(Lectura("L1", "S-TURB1", 4.2, "10:20"));
    histMalo.agregarLectura(Lectura("L2", "S-TURB1", 4.5, "10:25"));
    histMalo.agregarLectura(Lectura("L3", "S-TURB1", 4.8, "10:30"));
    assert(sonIguales(pred.calcularTendencia(histMalo), 4.5));
    assert(pred.predecirCalidad(histMalo, 4.0) == "MALA: se espera que pase el limite");

    cout << "[OK] Todas las pruebas de Predicciones pasaron exitosamente." << endl;
}

// 5. PRUEBA DE FLUJO INTEGRADO (INTERFAZ CONSOLA)
void probarFlujoInterfazIntegrado() {
    cout << "\n--- [PRUEBA 5] FLUJO INTEGRADO E INTERFAZ DE CONSOLA ---" << endl;
    SensorCloro cloro("S-CL2", "Red Municipal");
    Historial historialGeneral;
    Predicciones motorPrediccion;

    double medicionesSimuladas[] = {0.5, 1.2, 1.8}; // La tercera supera el limite de 1.5
    for (int i = 0; i < 3; i++) {
        double val = cloro.medir(medicionesSimuladas[i]);
        cloro.leerDato();

        Lectura reg("LEC-" + to_string(i + 1), cloro.obtenerId(), val, "2026-12-03 10:0" + to_string(i));
        reg.guardarLectura();
        historialGeneral.agregarLectura(reg);

        if (!cloro.validar()) {
            Alerta alerta("ALT-" + to_string(i + 1), "Cloro fuera de rango seguro: " + to_string(val), reg.obtenerFechaHora());
            alerta.generarAlerta();
            alerta.enviarNotificacion();
        }
    }

    string estadoFuturo = motorPrediccion.predecirCalidad(historialGeneral, cloro.obtenerLimite());
    cout << "Diagnostico de tendencia: " << estadoFuturo
         << " (Estimado: " << motorPrediccion.obtenerResultadoEstimado() << ")" << endl;

    assert(historialGeneral.obtenerTotal() == 3);
    cout << "[OK] Flujo integrado e interfaz validados correctamente." << endl;
}

int main() {
    cout << "  SUITE DE PRUEBAS AUTOMATIZADAS - CALIDAD DEL AGUA  " << endl;

    probarSensores();
    probarLecturasYHistorial();
    probarAlertas();
    probarPredicciones();
    probarFlujoInterfazIntegrado();
    
    cout << "  RESULTADO FINAL: 100% DE LAS PRUEBAS APROBADAS     " << endl;
        
    return 0;
}