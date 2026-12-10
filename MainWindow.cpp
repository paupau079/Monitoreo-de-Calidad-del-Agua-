#include "MainWindow.h"

#include "Sensores.cpp"
#include "Lectura.cpp"
#include "Alerta.cpp"
#include "Historial.cpp"
#include "Predicciones.cpp"

#include <QComboBox>
#include <QDateTime>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QFrame>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QListView>
#include <QMessageBox>
#include <QPalette>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTabWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>

#include <iostream>
#include <sstream>

namespace {

class CoutCapture {
public:
    CoutCapture() : buffer(), oldBuf(std::cout.rdbuf(buffer.rdbuf())) {}
    ~CoutCapture() { std::cout.rdbuf(oldBuf); }
    std::string str() const { return buffer.str(); }

private:
    std::ostringstream buffer;
    std::streambuf *oldBuf;
};

QString unidadPorTipo(const std::string &tipo) {
    if (tipo == "pH") return "pH";
    if (tipo == "STD") return "ppm";
    if (tipo == "Turbidez") return "NTU";
    if (tipo == "Cloro") return "mg/L";
    return "";
}

} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      historial(new Historial()),
      predicciones(new Predicciones()),
      alertas(new std::vector<Alerta>()),
      contadorLecturas(0),
      contadorAlertas(0),
      comboSensorMedicion(nullptr),
      spinValorMedido(nullptr),
      editFechaHora(nullptr),
      btnRegistrarMedicion(nullptr),
      btnLeerDato(nullptr),
      lblRangoSensorActual(nullptr),
      lblAlgoritmo(nullptr),
      lblEstimado(nullptr),
      lblResultadoPrediccion(nullptr),
      btnPredecir(nullptr),
      comboFiltroHistorial(nullptr),
      lblTotalHistorial(nullptr),
      tablaHistorial(nullptr),
      btnConsultarHistorial(nullptr),
      btnMostrarLectura(nullptr),
      tablaAlertas(nullptr),
      btnGenerarAlerta(nullptr),
      btnEnviarNotificacion(nullptr),
      txtConsola(nullptr),
      btnLimpiarConsola(nullptr) {
    // Instanciar los 4 sensores con sus clases y rangos originales
    sensores.push_back(new SensorPH("PH-01", "Tanque Principal"));
    sensores.push_back(new SensorSTD("STD-01", "Tanque Principal"));
    sensores.push_back(new SensorTurbidez("TURB-01", "Tanque Principal"));
    sensores.push_back(new SensorCloro("CL-01", "Tanque Principal"));

    tieneMedicion.assign(sensores.size(), false);
    ultimosValores.assign(sensores.size(), 0.0);

    construirInterfaz();
    actualizarTarjetasSensores();
    actualizarTablaHistorial();
    actualizarTablaAlertas();
    onSensorSeleccionado(0);
}

MainWindow::~MainWindow() {
    for (Sensor *sensor : sensores) {
        delete sensor;
    }
    sensores.clear();
    delete historial;
    delete predicciones;
    delete alertas;
}

void MainWindow::construirInterfaz() {
    setWindowTitle("Sistema de Monitoreo de Calidad del Agua (C++ / POO)");
    resize(1220, 820);

    setStyleSheet(
        "QMainWindow, QWidget#centralWidget { background-color: #f4f7fb; color: #0f172a; }"
        "QWidget#tabPage { background-color: #ffffff; color: #0f172a; }"
        "QLabel { color: #0f172a; background-color: transparent; }"
        "QGroupBox { font-weight: bold; color: #0f172a; border: 1px solid #cbd5e1; "
        "border-radius: 8px; margin-top: 12px; padding: 14px 12px 12px 12px; background-color: #ffffff; }"
        "QGroupBox::title { subcontrol-origin: margin; subcontrol-position: top left; "
        "left: 12px; padding: 0 6px; color: #0f172a; background-color: #ffffff; }"
        "QPushButton { background-color: #0284c7; color: #ffffff; border: none; border-radius: 6px; "
        "padding: 7px 14px; font-weight: 600; }"
        "QPushButton:hover { background-color: #0369a1; }"
        "QPushButton:pressed { background-color: #075985; }"
        "QPushButton#btnSecundario { background-color: #475569; color: #ffffff; }"
        "QPushButton#btnSecundario:hover { background-color: #334155; }"
        "QPushButton#btnAlerta { background-color: #dc2626; color: #ffffff; }"
        "QPushButton#btnAlerta:hover { background-color: #b91c1c; }"
        "QLineEdit, QDoubleSpinBox, QComboBox { border: 1px solid #cbd5e1; border-radius: 5px; "
        "padding: 6px 8px; background-color: #ffffff; color: #0f172a; "
        "selection-background-color: #0284c7; selection-color: #ffffff; }"
        "QLineEdit:focus, QDoubleSpinBox:focus, QComboBox:focus { border-color: #0284c7; }"
        "QComboBox QAbstractItemView { background-color: #ffffff; color: #0f172a; "
        "border: 1px solid #cbd5e1; selection-background-color: #0284c7; selection-color: #ffffff; "
        "outline: 0px; padding: 2px; }"
        "QComboBox QAbstractItemView::item { min-height: 26px; padding: 4px 8px; "
        "background-color: #ffffff; color: #0f172a; }"
        "QComboBox QAbstractItemView::item:hover, QComboBox QAbstractItemView::item:selected { "
        "background-color: #0284c7; color: #ffffff; }"
        "QTabWidget::pane { border: 1px solid #cbd5e1; border-radius: 8px; "
        "background-color: #ffffff; top: -1px; padding: 10px; }"
        "QTabBar::tab { background-color: #e2e8f0; color: #334155; border: 1px solid #cbd5e1; "
        "border-bottom: none; border-top-left-radius: 6px; border-top-right-radius: 6px; "
        "padding: 8px 18px; margin-right: 4px; font-weight: 600; }"
        "QTabBar::tab:hover { background-color: #cbd5e1; color: #0f172a; }"
        "QTabBar::tab:selected { background-color: #ffffff; color: #0284c7; "
        "border-bottom: 2px solid #ffffff; }"
        "QTableWidget { border: 1px solid #cbd5e1; border-radius: 6px; background-color: #ffffff; "
        "alternate-background-color: #f8fafc; gridline-color: #e2e8f0; color: #0f172a; "
        "selection-background-color: #e0f2fe; selection-color: #0f172a; }"
        "QTableWidget::item { color: #0f172a; padding: 5px; }"
        "QTableWidget::item:selected { background-color: #e0f2fe; color: #0f172a; }"
        "QHeaderView { background-color: #e2e8f0; }"
        "QHeaderView::section { background-color: #e2e8f0; color: #0f172a; font-weight: 600; "
        "padding: 7px 8px; border: none; border-right: 1px solid #cbd5e1; "
        "border-bottom: 1px solid #cbd5e1; }"
        "QTableCornerButton::section { background-color: #e2e8f0; border: none; "
        "border-bottom: 1px solid #cbd5e1; }"
        "QMessageBox { background-color: #ffffff; color: #0f172a; }"
        "QMessageBox QLabel { color: #0f172a; background-color: transparent; }"
    );

    auto *central = new QWidget(this);
    central->setObjectName("centralWidget");
    auto *mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(14, 14, 14, 14);
    mainLayout->setSpacing(10);

    // Encabezado
    auto *headerFrame = new QFrame();
    headerFrame->setStyleSheet(
        "QFrame { background-color: #0f172a; border-radius: 8px; padding: 10px 14px; }"
    );
    auto *headerLayout = new QHBoxLayout(headerFrame);
    auto *lblTitulo = new QLabel("Sistema de Monitoreo de Calidad del Agua");
    lblTitulo->setStyleSheet("color: #f8fafc; background-color: transparent; font-size: 18px; font-weight: bold;");
    auto *lblSubtitulo = new QLabel("Sensores: pH, STD, Turbidez, Cloro | Algoritmo: " +
                                    QString::fromStdString(predicciones->obtenerAlgoritmo()));
    lblSubtitulo->setStyleSheet("color: #cbd5e1; background-color: transparent; font-size: 12px;");
    headerLayout->addWidget(lblTitulo);
    headerLayout->addStretch();
    headerLayout->addWidget(lblSubtitulo);
    mainLayout->addWidget(headerFrame);

    // Tarjetas de los 4 sensores (siempre visibles)
    auto *cardsLayout = new QHBoxLayout();
    cardsLayout->setSpacing(10);
    tarjetasSensores.resize(sensores.size());

    for (size_t i = 0; i < sensores.size(); ++i) {
        auto *card = new QFrame();
        card->setStyleSheet(
            "QFrame { background-color: #ffffff; border: 1px solid #cbd5e1; border-radius: 8px; }"
        );
        auto *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(12, 10, 12, 10);
        cardLayout->setSpacing(4);

        auto *lblEstado = new QLabel();
        lblEstado->setStyleSheet("font-weight: bold; font-size: 13px; color: #0f172a; background-color: transparent; border: none;");
        lblEstado->setWordWrap(true);

        auto *lblLimites = new QLabel();
        lblLimites->setStyleSheet("font-size: 12px; color: #475569; background-color: transparent; border: none;");

        auto *lblValor = new QLabel();
        lblValor->setStyleSheet("font-size: 18px; font-weight: bold; color: #0284c7; background-color: transparent; border: none;");

        auto *lblValidacion = new QLabel();
        lblValidacion->setAlignment(Qt::AlignCenter);

        auto *lblPrediccion = new QLabel();
        lblPrediccion->setWordWrap(true);
        lblPrediccion->setStyleSheet("font-size: 11px; color: #334155; background-color: transparent; border: none; padding-top: 2px;");

        cardLayout->addWidget(lblEstado);
        cardLayout->addWidget(lblLimites);
        cardLayout->addWidget(lblValor);
        cardLayout->addWidget(lblValidacion);
        cardLayout->addWidget(lblPrediccion);

        tarjetasSensores[i] = {lblEstado, lblLimites, lblValor, lblValidacion, lblPrediccion};
        cardsLayout->addWidget(card);
    }
    mainLayout->addLayout(cardsLayout);

    // Helper local para asegurar contraste en la lista desplegable de cada QComboBox
    auto configurarPopupCombo = [](QComboBox *combo) {
        auto *listView = new QListView(combo);
        listView->setStyleSheet(
            "QListView { background-color: #ffffff; color: #0f172a; border: 1px solid #cbd5e1; outline: 0px; }"
            "QListView::item { padding: 5px 8px; color: #0f172a; background-color: #ffffff; }"
            "QListView::item:hover, QListView::item:selected { background-color: #0284c7; color: #ffffff; }"
        );
        combo->setView(listView);
    };

    // Contenedor principal de pestañas para las secciones de trabajo
    auto *tabs = new QTabWidget();

    // Pestaña 1: Medición y Predicción
    auto *tabMedicionPrediccion = new QWidget();
    tabMedicionPrediccion->setObjectName("tabPage");
    auto *medPredLayout = new QHBoxLayout(tabMedicionPrediccion);
    medPredLayout->setContentsMargins(6, 6, 6, 6);
    medPredLayout->setSpacing(14);

    // Grupo: Medición y Lectura
    auto *grpMedicion = new QGroupBox("Lectura y Validación de Sensores");
    auto *formMedicion = new QFormLayout(grpMedicion);
    formMedicion->setSpacing(10);

    comboSensorMedicion = new QComboBox();
    configurarPopupCombo(comboSensorMedicion);
    for (Sensor *s : sensores) {
        comboSensorMedicion->addItem(QString::fromStdString(s->obtenerEstado()));
    }

    spinValorMedido = new QDoubleSpinBox();
    spinValorMedido->setRange(-100.0, 10000.0);
    spinValorMedido->setDecimals(2);
    spinValorMedido->setValue(7.0);

    editFechaHora = new QLineEdit(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    lblRangoSensorActual = new QLabel();
    lblRangoSensorActual->setStyleSheet("color: #334155; background-color: transparent; font-size: 12px; font-weight: 600;");

    auto *botonesMedicionLayout = new QHBoxLayout();
    btnRegistrarMedicion = new QPushButton("Medir y Guardar Lectura");
    btnLeerDato = new QPushButton("Leer Dato (leerDato)");
    btnLeerDato->setObjectName("btnSecundario");
    botonesMedicionLayout->addWidget(btnRegistrarMedicion);
    botonesMedicionLayout->addWidget(btnLeerDato);

    formMedicion->addRow("Sensor:", comboSensorMedicion);
    formMedicion->addRow("Rango válido:", lblRangoSensorActual);
    formMedicion->addRow("Valor medido:", spinValorMedido);
    formMedicion->addRow("Fecha y hora:", editFechaHora);
    formMedicion->addRow(botonesMedicionLayout);

    // Grupo: Predicciones
    auto *grpPredicciones = new QGroupBox("Predicción de Calidad del Agua");
    auto *predLayout = new QVBoxLayout(grpPredicciones);
    predLayout->setSpacing(10);

    lblAlgoritmo = new QLabel("Algoritmo: " + QString::fromStdString(predicciones->obtenerAlgoritmo()));
    lblAlgoritmo->setStyleSheet("color: #334155; background-color: transparent; font-size: 12px;");
    lblAlgoritmo->setWordWrap(true);

    lblEstimado = new QLabel("Tendencia estimada (últimas 3 lecturas): 0.00");
    lblEstimado->setStyleSheet("font-size: 14px; font-weight: 600; color: #0f172a; background-color: transparent;");

    lblResultadoPrediccion = new QLabel("SIN DATOS: aun no hay lecturas registradas");
    lblResultadoPrediccion->setWordWrap(true);
    lblResultadoPrediccion->setAlignment(Qt::AlignCenter);

    btnPredecir = new QPushButton("Calcular Tendencia y Predecir Calidad");

    predLayout->addWidget(lblAlgoritmo);
    predLayout->addWidget(lblEstimado);
    predLayout->addWidget(lblResultadoPrediccion);
    predLayout->addStretch();
    predLayout->addWidget(btnPredecir);

    medPredLayout->addWidget(grpMedicion, 1);
    medPredLayout->addWidget(grpPredicciones, 1);
    tabs->addTab(tabMedicionPrediccion, "Medición y Predicción");

    // Pestaña 2: Historial de Lecturas
    auto *tabHistorial = new QWidget();
    tabHistorial->setObjectName("tabPage");
    auto *histLayout = new QVBoxLayout(tabHistorial);
    histLayout->setContentsMargins(6, 6, 6, 6);
    histLayout->setSpacing(10);

    auto *histTopBar = new QHBoxLayout();
    auto *lblFiltrar = new QLabel("Filtrar:");
    lblFiltrar->setStyleSheet("font-weight: 600; color: #0f172a; background-color: transparent;");
    comboFiltroHistorial = new QComboBox();
    configurarPopupCombo(comboFiltroHistorial);
    comboFiltroHistorial->addItem("Todos los sensores", QString(""));
    for (Sensor *s : sensores) {
        comboFiltroHistorial->addItem(
            QString::fromStdString(s->obtenerId() + " (" + s->obtenerTipo() + ")"),
            QString::fromStdString(s->obtenerId())
        );
    }
    lblTotalHistorial = new QLabel("Total de registros: 0");
    lblTotalHistorial->setStyleSheet("font-weight: 600; color: #0f172a; background-color: transparent;");
    btnConsultarHistorial = new QPushButton("Consultar Historial");
    btnConsultarHistorial->setObjectName("btnSecundario");
    btnMostrarLectura = new QPushButton("Mostrar Lectura");

    histTopBar->addWidget(lblFiltrar);
    histTopBar->addWidget(comboFiltroHistorial);
    histTopBar->addWidget(lblTotalHistorial);
    histTopBar->addStretch();
    histTopBar->addWidget(btnMostrarLectura);
    histTopBar->addWidget(btnConsultarHistorial);

    tablaHistorial = new QTableWidget(0, 4);
    tablaHistorial->setHorizontalHeaderLabels({"ID Lectura", "ID Sensor", "Valor", "Fecha y Hora"});
    tablaHistorial->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tablaHistorial->verticalHeader()->setVisible(false);
    tablaHistorial->setAlternatingRowColors(true);
    tablaHistorial->setSelectionBehavior(QAbstractItemView::SelectRows);
    tablaHistorial->setSelectionMode(QAbstractItemView::SingleSelection);
    tablaHistorial->setEditTriggers(QAbstractItemView::NoEditTriggers);

    histLayout->addLayout(histTopBar);
    histLayout->addWidget(tablaHistorial);
    tabs->addTab(tabHistorial, "Historial de Lecturas");

    // Pestaña 3: Alertas
    auto *tabAlertas = new QWidget();
    tabAlertas->setObjectName("tabPage");
    auto *alertLayout = new QVBoxLayout(tabAlertas);
    alertLayout->setContentsMargins(6, 6, 6, 6);
    alertLayout->setSpacing(10);

    auto *alertTopBar = new QHBoxLayout();
    auto *lblAlertasInfo = new QLabel("Registro de alertas generadas por lecturas fuera de rango");
    lblAlertasInfo->setStyleSheet("font-weight: 600; color: #0f172a; background-color: transparent;");
    btnGenerarAlerta = new QPushButton("Ejecutar generarAlerta()");
    btnGenerarAlerta->setObjectName("btnAlerta");
    btnEnviarNotificacion = new QPushButton("Ejecutar enviarNotificacion()");
    btnEnviarNotificacion->setObjectName("btnSecundario");
    alertTopBar->addWidget(lblAlertasInfo);
    alertTopBar->addStretch();
    alertTopBar->addWidget(btnGenerarAlerta);
    alertTopBar->addWidget(btnEnviarNotificacion);

    tablaAlertas = new QTableWidget(0, 3);
    tablaAlertas->setHorizontalHeaderLabels({"ID Alerta", "Fecha", "Mensaje"});
    tablaAlertas->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    tablaAlertas->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    tablaAlertas->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    tablaAlertas->verticalHeader()->setVisible(false);
    tablaAlertas->setAlternatingRowColors(true);
    tablaAlertas->setSelectionBehavior(QAbstractItemView::SelectRows);
    tablaAlertas->setSelectionMode(QAbstractItemView::SingleSelection);
    tablaAlertas->setEditTriggers(QAbstractItemView::NoEditTriggers);

    alertLayout->addLayout(alertTopBar);
    alertLayout->addWidget(tablaAlertas);
    tabs->addTab(tabAlertas, "Alertas");

    // Pestaña 4: Consola / Salida
    auto *tabConsola = new QWidget();
    tabConsola->setObjectName("tabPage");
    auto *consolaLayout = new QVBoxLayout(tabConsola);
    consolaLayout->setContentsMargins(6, 6, 6, 6);
    consolaLayout->setSpacing(10);

    auto *consolaHeader = new QHBoxLayout();
    auto *lblConsolaTitulo = new QLabel("Salida de Métodos Originales (std::cout)");
    lblConsolaTitulo->setStyleSheet("font-weight: 600; color: #0f172a; background-color: transparent;");
    btnLimpiarConsola = new QPushButton("Limpiar Salida");
    btnLimpiarConsola->setObjectName("btnSecundario");
    consolaHeader->addWidget(lblConsolaTitulo);
    consolaHeader->addStretch();
    consolaHeader->addWidget(btnLimpiarConsola);

    txtConsola = new QPlainTextEdit();
    txtConsola->setReadOnly(true);
    txtConsola->setStyleSheet(
        "QPlainTextEdit { background-color: #0f172a; color: #e2e8f0; border: 1px solid #1e293b; "
        "font-family: Consolas, 'Courier New', monospace; font-size: 12px; border-radius: 6px; padding: 8px; }"
    );

    consolaLayout->addLayout(consolaHeader);
    consolaLayout->addWidget(txtConsola);
    tabs->addTab(tabConsola, "Consola / Salida");

    mainLayout->addWidget(tabs, 1);

    setCentralWidget(central);

    // Conexiones de señales y slots
    connect(comboSensorMedicion, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onSensorSeleccionado);
    connect(btnRegistrarMedicion, &QPushButton::clicked,
            this, &MainWindow::onRegistrarMedicion);
    connect(btnLeerDato, &QPushButton::clicked,
            this, &MainWindow::onLeerDatoSensor);
    connect(btnPredecir, &QPushButton::clicked,
            this, &MainWindow::onPredecirCalidad);
    connect(comboFiltroHistorial, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onFiltroHistorialCambiado);
    connect(btnConsultarHistorial, &QPushButton::clicked,
            this, &MainWindow::onConsultarHistorial);
    connect(btnMostrarLectura, &QPushButton::clicked,
            this, &MainWindow::onMostrarLecturaSeleccionada);
    connect(btnGenerarAlerta, &QPushButton::clicked,
            this, &MainWindow::onGenerarAlertaSeleccionada);
    connect(btnEnviarNotificacion, &QPushButton::clicked,
            this, &MainWindow::onEnviarNotificacionSeleccionada);
    connect(btnLimpiarConsola, &QPushButton::clicked,
            this, &MainWindow::onLimpiarConsola);
}

void MainWindow::onSensorSeleccionado(int index) {
    if (index < 0 || index >= static_cast<int>(sensores.size())) {
        return;
    }
    Sensor *s = sensores[index];
    QString unidad = unidadPorTipo(s->obtenerTipo());
    lblRangoSensorActual->setText(
        QString("%1 a %2 %3")
            .arg(s->obtenerLimiteMinimo(), 0, 'f', 2)
            .arg(s->obtenerLimite(), 0, 'f', 2)
            .arg(unidad)
    );

    // Sugerir un valor inicial razonable dentro del rango si no hay medición previa
    if (!tieneMedicion[index]) {
        double puntoMedio = (s->obtenerLimiteMinimo() + s->obtenerLimite()) / 2.0;
        spinValorMedido->setValue(puntoMedio);
    } else {
        spinValorMedido->setValue(ultimosValores[index]);
    }

    actualizarPanelPrediccion(index);
}

void MainWindow::onRegistrarMedicion() {
    int index = comboSensorMedicion->currentIndex();
    if (index < 0 || index >= static_cast<int>(sensores.size())) {
        return;
    }

    Sensor *sensor = sensores[index];
    double valorEntrada = spinValorMedido->value();

    QString fechaQStr = editFechaHora->text().trimmed();
    if (fechaQStr.isEmpty()) {
        fechaQStr = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
        editFechaHora->setText(fechaQStr);
    }
    std::string fechaStr = fechaQStr.toStdString();

    // 1. Medir y validar con el sensor existente
    double valorMedido = sensor->medir(valorEntrada);
    bool esValido = sensor->validar();
    tieneMedicion[index] = true;
    ultimosValores[index] = valorMedido;

    // 2. Crear Lectura, llamar guardarLectura() y agregar al Historial
    contadorLecturas++;
    std::string idLectura = "L-" + QString("%1").arg(contadorLecturas, 3, 10, QChar('0')).toStdString();
    Lectura nuevaLectura(idLectura, sensor->obtenerId(), valorMedido, fechaStr);

    {
        CoutCapture captura;
        nuevaLectura.guardarLectura();
        agregarLogConsola("Lectura::guardarLectura()", captura.str());
    }

    historial->agregarLectura(nuevaLectura);

    // 3. Si validar() falla, crear Alerta y llamar generarAlerta() + enviarNotificacion()
    if (!esValido) {
        contadorAlertas++;
        std::string idAlerta = "A-" + QString("%1").arg(contadorAlertas, 3, 10, QChar('0')).toStdString();
        QString msgQ = QString("Sensor %1 (%2) fuera de rango: %3 (permitido: %4 - %5)")
                           .arg(QString::fromStdString(sensor->obtenerId()))
                           .arg(QString::fromStdString(sensor->obtenerTipo()))
                           .arg(valorMedido, 0, 'f', 2)
                           .arg(sensor->obtenerLimiteMinimo(), 0, 'f', 2)
                           .arg(sensor->obtenerLimite(), 0, 'f', 2);
        Alerta nuevaAlerta(idAlerta, msgQ.toStdString(), fechaStr);
        alertas->push_back(nuevaAlerta);

        CoutCapture captura;
        nuevaAlerta.generarAlerta();
        nuevaAlerta.enviarNotificacion();
        agregarLogConsola("Alerta::generarAlerta() + enviarNotificacion()", captura.str());
    }

    // Actualizar fecha sugerida para la siguiente lectura
    editFechaHora->setText(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));

    actualizarTarjetasSensores();
    actualizarTablaHistorial();
    actualizarTablaAlertas();
    actualizarPanelPrediccion(index);
}

void MainWindow::onLeerDatoSensor() {
    int index = comboSensorMedicion->currentIndex();
    if (index < 0 || index >= static_cast<int>(sensores.size())) {
        return;
    }

    CoutCapture captura;
    sensores[index]->leerDato();
    agregarLogConsola("Sensor::leerDato()", captura.str());
}

void MainWindow::onPredecirCalidad() {
    int index = comboSensorMedicion->currentIndex();
    if (index < 0 || index >= static_cast<int>(sensores.size())) {
        return;
    }
    actualizarPanelPrediccion(index);
}

void MainWindow::onFiltroHistorialCambiado(int) {
    actualizarTablaHistorial();
}

void MainWindow::onConsultarHistorial() {
    QString idFiltro = comboFiltroHistorial->currentData().toString();
    Historial historialMostrado = idFiltro.isEmpty()
                                      ? *historial
                                      : historial->filtrarPorSensor(idFiltro.toStdString());

    CoutCapture captura;
    historialMostrado.consultarHistorial();
    agregarLogConsola("Historial::consultarHistorial()", captura.str());
}

void MainWindow::onMostrarLecturaSeleccionada() {
    int row = tablaHistorial->currentRow();
    QString idFiltro = comboFiltroHistorial->currentData().toString();
    Historial historialMostrado = idFiltro.isEmpty()
                                      ? *historial
                                      : historial->filtrarPorSensor(idFiltro.toStdString());

    if (row < 0 || row >= historialMostrado.obtenerTotal()) {
        QMessageBox::information(this, "Historial", "Selecciona una lectura de la tabla primero.");
        return;
    }

    Lectura lectura = historialMostrado.obtenerLectura(row);
    CoutCapture captura;
    lectura.mostrarLectura();
    agregarLogConsola("Lectura::mostrarLectura()", captura.str());
}

void MainWindow::onGenerarAlertaSeleccionada() {
    int row = tablaAlertas->currentRow();
    if (row < 0 || row >= static_cast<int>(alertas->size())) {
        QMessageBox::information(this, "Alertas", "Selecciona una alerta de la tabla primero.");
        return;
    }

    CoutCapture captura;
    (*alertas)[row].generarAlerta();
    agregarLogConsola("Alerta::generarAlerta()", captura.str());
}

void MainWindow::onEnviarNotificacionSeleccionada() {
    int row = tablaAlertas->currentRow();
    if (row < 0 || row >= static_cast<int>(alertas->size())) {
        QMessageBox::information(this, "Alertas", "Selecciona una alerta de la tabla primero.");
        return;
    }

    CoutCapture captura;
    (*alertas)[row].enviarNotificacion();
    agregarLogConsola("Alerta::enviarNotificacion()", captura.str());
}

void MainWindow::onLimpiarConsola() {
    txtConsola->clear();
}

void MainWindow::actualizarTarjetasSensores() {
    for (size_t i = 0; i < sensores.size(); ++i) {
        Sensor *s = sensores[i];
        SensorCardUI &ui = tarjetasSensores[i];
        QString unidad = unidadPorTipo(s->obtenerTipo());

        ui.lblEstado->setText(QString::fromStdString(s->obtenerEstado()));
        ui.lblLimites->setText(
            QString("Rango: %1 - %2 %3")
                .arg(s->obtenerLimiteMinimo(), 0, 'f', 2)
                .arg(s->obtenerLimite(), 0, 'f', 2)
                .arg(unidad)
        );

        if (tieneMedicion[i]) {
            ui.lblValor->setText(QString("%1 %2").arg(ultimosValores[i], 0, 'f', 2).arg(unidad));
            bool valido = s->validar();
            ui.lblValidacion->setText(valido ? "VALIDO" : "FUERA DE RANGO");
            ui.lblValidacion->setStyleSheet(estiloEstadoValidacion(valido, true));
        } else {
            ui.lblValor->setText("-- " + unidad);
            ui.lblValidacion->setText("SIN MEDICION");
            ui.lblValidacion->setStyleSheet(estiloEstadoValidacion(false, false));
        }

        Historial historialSensor = historial->filtrarPorSensor(s->obtenerId());
        std::string pred = predicciones->predecirCalidad(
            historialSensor,
            s->obtenerLimiteMinimo(),
            s->obtenerLimite()
        );
        ui.lblPrediccion->setText(
            QString("Predicción (%1): %2")
                .arg(predicciones->obtenerResultadoEstimado(), 0, 'f', 2)
                .arg(QString::fromStdString(pred))
        );
    }
}

void MainWindow::actualizarTablaHistorial() {
    QString idFiltro = comboFiltroHistorial->currentData().toString();
    Historial historialMostrado = idFiltro.isEmpty()
                                      ? *historial
                                      : historial->filtrarPorSensor(idFiltro.toStdString());

    int total = historialMostrado.obtenerTotal();
    lblTotalHistorial->setText(QString("Total de registros: %1").arg(total));

    tablaHistorial->setRowCount(total);
    for (int i = 0; i < total; ++i) {
        Lectura l = historialMostrado.obtenerLectura(i);
        tablaHistorial->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(l.obtenerIdLectura())));
        tablaHistorial->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(l.obtenerIdSensor())));
        tablaHistorial->setItem(i, 2, new QTableWidgetItem(QString::number(l.obtenerValor(), 'f', 2)));
        tablaHistorial->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(l.obtenerFechaHora())));
    }
}

void MainWindow::actualizarTablaAlertas() {
    int total = static_cast<int>(alertas->size());
    tablaAlertas->setRowCount(total);
    for (int i = 0; i < total; ++i) {
        Alerta &a = (*alertas)[i];
        tablaAlertas->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(a.obtenerIdAlerta())));
        tablaAlertas->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(a.obtenerFecha())));
        tablaAlertas->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(a.obtenerMensaje())));
    }
}

void MainWindow::actualizarPanelPrediccion(int sensorIndex) {
    if (sensorIndex < 0 || sensorIndex >= static_cast<int>(sensores.size())) {
        return;
    }
    Sensor *s = sensores[sensorIndex];
    Historial historialSensor = historial->filtrarPorSensor(s->obtenerId());

    predicciones->calcularTendencia(historialSensor);
    std::string resultado = predicciones->predecirCalidad(
        historialSensor,
        s->obtenerLimiteMinimo(),
        s->obtenerLimite()
    );

    lblAlgoritmo->setText("Algoritmo: " + QString::fromStdString(predicciones->obtenerAlgoritmo()));
    lblEstimado->setText(
        QString("Tendencia estimada (%1): %2 %3")
            .arg(QString::fromStdString(s->obtenerId()))
            .arg(predicciones->obtenerResultadoEstimado(), 0, 'f', 2)
            .arg(unidadPorTipo(s->obtenerTipo()))
    );
    lblResultadoPrediccion->setText(QString::fromStdString(resultado));
    lblResultadoPrediccion->setStyleSheet(estiloEstadoPrediccion(resultado));
}

void MainWindow::agregarLogConsola(const QString &titulo, const std::string &textoCapturado) {
    QString limpio = QString::fromStdString(textoCapturado).trimmed();
    txtConsola->appendPlainText(QString("[%1]\n%2\n").arg(titulo, limpio));
}

QString MainWindow::estiloEstadoValidacion(bool valido, bool tieneDato) const {
    if (!tieneDato) {
        return "background-color: #e2e8f0; color: #475569; border-radius: 4px; "
               "padding: 3px 6px; font-weight: bold; font-size: 11px; border: none;";
    }
    if (valido) {
        return "background-color: #dcfce7; color: #166534; border-radius: 4px; "
               "padding: 3px 6px; font-weight: bold; font-size: 11px; border: none;";
    }
    return "background-color: #fee2e2; color: #991b1b; border-radius: 4px; "
           "padding: 3px 6px; font-weight: bold; font-size: 11px; border: none;";
}

QString MainWindow::estiloEstadoPrediccion(const std::string &resultado) const {
    if (resultado.rfind("BUENA", 0) == 0) {
        return "background-color: #dcfce7; color: #166534; border-radius: 6px; "
               "padding: 8px; font-weight: bold;";
    }
    if (resultado.rfind("EN RIESGO", 0) == 0) {
        return "background-color: #fef3c7; color: #92400e; border-radius: 6px; "
               "padding: 8px; font-weight: bold;";
    }
    if (resultado.rfind("MALA", 0) == 0) {
        return "background-color: #fee2e2; color: #991b1b; border-radius: 6px; "
               "padding: 8px; font-weight: bold;";
    }
    return "background-color: #e2e8f0; color: #475569; border-radius: 6px; "
           "padding: 8px; font-weight: bold;";
}
