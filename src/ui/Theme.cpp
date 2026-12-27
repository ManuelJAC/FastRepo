#include "ui/Theme.h"
#include <QApplication>
#include <QFile>
#include <QPalette>
#include <QStyleHints>

void applyDarkTheme(QApplication& app) {
    QApplication::setStyle("Fusion"); // mismo aspecto en todos los sistemas
#if QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
    app.styleHints()->setColorScheme(Qt::ColorScheme::Dark); // barra de título y menús del sistema
#endif
    // Colores de lo que no cubre la hoja de estilos
    QPalette palette = app.palette();
    palette.setColor(QPalette::Window, QColor("#12141a"));
    palette.setColor(QPalette::Base, QColor("#1b1e27"));
    palette.setColor(QPalette::Button, QColor("#252935"));
    palette.setColor(QPalette::WindowText, QColor("#e6e8ee"));
    palette.setColor(QPalette::Text, QColor("#e6e8ee"));
    palette.setColor(QPalette::ButtonText, QColor("#e6e8ee"));
    palette.setColor(QPalette::Highlight, QColor("#2f6bde"));
    app.setPalette(palette);

    QFile file(":/dark.qss");
    if (file.open(QIODevice::ReadOnly)) app.setStyleSheet(QString::fromUtf8(file.readAll()));
}
