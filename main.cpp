#include "MainWindow.h"
#include <QApplication>
#include <QPalette>
#include <QStyleFactory>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Usar Fusion con paleta clara explícita para evitar que el tema oscuro del sistema
    // invierta textos o fondos en desplegables, pestañas, encabezados y etiquetas.
    app.setStyle(QStyleFactory::create("Fusion"));
    QPalette paletaClara;
    paletaClara.setColor(QPalette::Window, QColor("#f4f7fb"));
    paletaClara.setColor(QPalette::WindowText, QColor("#0f172a"));
    paletaClara.setColor(QPalette::Base, QColor("#ffffff"));
    paletaClara.setColor(QPalette::AlternateBase, QColor("#f8fafc"));
    paletaClara.setColor(QPalette::Text, QColor("#0f172a"));
    paletaClara.setColor(QPalette::Button, QColor("#e2e8f0"));
    paletaClara.setColor(QPalette::ButtonText, QColor("#0f172a"));
    paletaClara.setColor(QPalette::BrightText, QColor("#ffffff"));
    paletaClara.setColor(QPalette::Highlight, QColor("#0284c7"));
    paletaClara.setColor(QPalette::HighlightedText, QColor("#ffffff"));
    paletaClara.setColor(QPalette::PlaceholderText, QColor("#64748b"));
    paletaClara.setColor(QPalette::ToolTipBase, QColor("#0f172a"));
    paletaClara.setColor(QPalette::ToolTipText, QColor("#f8fafc"));
    app.setPalette(paletaClara);

    MainWindow ventana;
    ventana.show();
    return app.exec();
}
