cmake_minimum_required(VERSION 3.16)
project(MonitoreoCalidadAgua LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(ARCHIVOS_DOMINIO
    Sensores.cpp
    Lectura.cpp
    Alerta.cpp
    Historial.cpp
    Predicciones.cpp
)
set_source_files_properties(${ARCHIVOS_DOMINIO} PROPERTIES HEADER_FILE_ONLY TRUE)

qt_add_executable(MonitoreoCalidadAgua
    main.cpp
    MainWindow.cpp
    MainWindow.h
    ${ARCHIVOS_DOMINIO}
)

target_link_libraries(MonitoreoCalidadAgua PRIVATE Qt6::Widgets)

set_target_properties(MonitoreoCalidadAgua PROPERTIES
    WIN32_EXECUTABLE TRUE
)
