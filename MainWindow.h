#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <string>
#include <vector>

class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QPlainTextEdit;
class QPushButton;
class QTableWidget;

class Sensor;
class Historial;
class Predicciones;
class Alerta;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onSensorSeleccionado(int index);
    void onRegistrarMedicion();
    void onLeerDatoSensor();
    void onPredecirCalidad();
    void onFiltroHistorialCambiado(int index);
    void onConsultarHistorial();
    void onMostrarLecturaSeleccionada();
    void onGenerarAlertaSeleccionada();
    void onEnviarNotificacionSeleccionada();
    void onLimpiarConsola();

private:
    struct SensorCardUI {
        QLabel *lblEstado;
        QLabel *lblLimites;
        QLabel *lblValor;
        QLabel *lblValidacion;
        QLabel *lblPrediccion;
    };

    void construirInterfaz();
    void actualizarTarjetasSensores();
    void actualizarTablaHistorial();
    void actualizarTablaAlertas();
    void actualizarPanelPrediccion(int sensorIndex);
    void agregarLogConsola(const QString &titulo, const std::string &textoCapturado);
    QString estiloEstadoValidacion(bool valido, bool tieneDato) const;
    QString estiloEstadoPrediccion(const std::string &resultado) const;

    // Clases del dominio existentes (sin modificar)
    std::vector<Sensor *> sensores;
    std::vector<bool> tieneMedicion;
    std::vector<double> ultimosValores;
    Historial *historial;
    Predicciones *predicciones;
    std::vector<Alerta> *alertas;
    int contadorLecturas;
    int contadorAlertas;

    // Controles de la interfaz
    std::vector<SensorCardUI> tarjetasSensores;

    QComboBox *comboSensorMedicion;
    QDoubleSpinBox *spinValorMedido;
    QLineEdit *editFechaHora;
    QPushButton *btnRegistrarMedicion;
    QPushButton *btnLeerDato;
    QLabel *lblRangoSensorActual;

    QLabel *lblAlgoritmo;
    QLabel *lblEstimado;
    QLabel *lblResultadoPrediccion;
    QPushButton *btnPredecir;

    QComboBox *comboFiltroHistorial;
    QLabel *lblTotalHistorial;
    QTableWidget *tablaHistorial;
    QPushButton *btnConsultarHistorial;
    QPushButton *btnMostrarLectura;

    QTableWidget *tablaAlertas;
    QPushButton *btnGenerarAlerta;
    QPushButton *btnEnviarNotificacion;

    QPlainTextEdit *txtConsola;
    QPushButton *btnLimpiarConsola;
};

#endif // MAINWINDOW_H
