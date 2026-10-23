# Monitoreo de Calidad del Agua

Proyecto desarrollado en C++ para representar un sistema
básico de monitoreo de parámetros de calidad del agua mediante
programación orientada a objetos (POO).

## Descripción

El programa contiene clases para representar sensores, registrar
lecturas, generar alertas, consultar un historial y estimar una
tendencia a partir de las lecturas recientes.

### Componentes principales

-   `Sensor`: clase base con identificador, tipo y ubicación.
-   `SensorPH`: registra y valida valores de pH.
-   `SensorSTD`: registra y valida sólidos totales disueltos (ppm).
-   `SensorTurbidez`: registra y valida turbidez (NTU).
-   `SensorCloro`: registra y valida el nivel de cloro.
-   `Lectura`: almacena el identificador, el valor y la fecha/hora de
    una lectura.
-   `Alerta`: muestra los datos de una alerta y un mensaje de
    notificación.
-   `Historial`: guarda lecturas en un `vector` y permite consultarlas.
-   `Predicciones`: calcula el promedio de hasta las tres lecturas más
    recientes y clasifica la tendencia frente a un límite.

## Requisitos

-   Un compilador de C++ que admita C++11 o posterior, por ejemplo
    `g++`.
-   Git, si se desea clonar el repositorio.

No se requieren bibliotecas externas: el código utiliza las bibliotecas
estándar `iostream`, `string` y `vector`.

## Obtener el proyecto

Clona el repositorio y entra en su directorio:

``` bash
git clone https://github.com/paupau079/Monitoreo-de-Calidad-del-Agua-.git
cd Monitoreo-de-Calidad-del-Agua-
```

Si ya descargaste el proyecto, abre una terminal en la carpeta donde se
encuentra `Calidad_del_agua_v5.cpp`.

## Compilar

Desde la carpeta que contiene el archivo fuente, ejecuta:

``` bash
g++ -std=c++11 -Wall -Wextra -pedantic Calidad_del_agua_v5.cpp -o monitoreo_agua
```

Si tu compilador tiene otro nombre o usas un entorno de desarrollo
integrado, crea un proyecto de consola en C++ e incluye
`Calidad_del_agua_v5.cpp`.

## Ejecutar

En Linux o macOS:

``` bash
./monitoreo_agua
```

En Windows, desde PowerShell o CMD:

``` powershell
.\monitoreo_agua.exe
```

## Tecnologías y conceptos

-   C++
-   Programación orientada a objetos
-   Clases y objetos
-   Encapsulamiento
-   Herencia
-   Uso de `vector` para almacenar lecturas

## Equipo

Equipo 5 --- Proyecto integrador de Programación Orientada a Objetos.

## Repositorio

https://github.com/paupau079/Monitoreo-de-Calidad-del-Agua-.git
