# Sistema de Monitoreo de Calidad del Agua

Aplicacion de consola en C++ orientada a objetos para registrar mediciones de calidad del agua, validar parametros mediante polimorfismo, almacenar un historial de lecturas, disparar alertas cuando un valor queda fuera de rango y estimar tendencias de calidad.

## Caracteristicas principales
- **Modelado de sensores con abstraccion y polimorfismo:** Clase base `Sensor` y clases derivadas `SensorPH`, `SensorSTD`, `SensorTurbidez` y `SensorCloro`.
- **Registro y validacion de lecturas:** Creacion de objetos `Lectura`, almacenamiento en `Historial` y emision de `Alerta` (`generarAlerta()` y `enviarNotificacion()`) cuando `validar()` retorna `false`.
- **Prediccion de calidad:** Calculo de promedio de las ultimas lecturas y clasificacion del estado (`SIN DATOS`, `BUENA`, `EN RIESGO` o `MALA`) respecto al limite del sensor mediante `Predicciones`.
- **Interfaz interactiva en consola:** Menu repetitivo en `main.cpp` gestionando los sensores a traves de `vector<Sensor*>`.

## Requisitos
- Compilador compatible con C++17 o superior (por ejemplo, `g++` de MinGW/MSYS2 en Windows, `g++` en Linux o `clang++` en macOS).
- Terminal o consola de comandos.

## Estructura de carpetas
```text
proyecto-calidad-agua/
├── main.cpp
├── Sensores.cpp
├── Lectura.cpp
├── Alerta.cpp
├── Historial.cpp
├── Predicciones.cpp
└── README.md
```

## Compilacion y ejecucion

### Linux y macOS
Abre una terminal en la carpeta del proyecto y ejecuta:
```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o monitoreo
./monitore
```

### Windows (PowerShell o CMD)
Abre una terminal en la carpeta del proyecto y ejecuta:
```powershell
g++ -std=c++17 -Wall -Wextra main.cpp -o monitoreo.exe
.\monitore.exe
```

## Limitaciones conocidas
- **Persistencia en memoria:** Las lecturas, alertas y calculos de tendencia se mantienen unicamente durante la ejecucion actual; al cerrar el programa no se guardan en disco ni en base de datos.
- **Catalogo fijo de sensores:** Los sensores disponibles se inicializan al inicio en `main.cpp` y no incluyen una opcion en el menu para agregar o eliminar sensores en tiempo de ejecucion.
- **Algoritmo de prediccion simple:** `Predicciones` calcula el promedio simple de hasta las ultimas 3 lecturas sin ponderacion temporal ni analisis estacional.
- **Fecha y hora manual:** El registro de lecturas solicita la fecha y hora como texto (con un valor por defecto si se deja vacia) en lugar de obtener la hora del sistema automaticamente.
- **Estructura de archivos `.cpp`:** Los modulos estan implementados en archivos `.cpp` incluidos directamente mediante `#include` con guardas de inclusion, en lugar de separar declaraciones en cabeceras (`.h`/`.hpp`) e implementaciones en unidades de traduccion independientes.