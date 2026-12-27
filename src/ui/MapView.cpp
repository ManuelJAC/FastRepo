#include "ui/MapView.h"
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QWebEnginePage>
#include <QWebEngineSettings>

static QString toJs(const QString& function, const QJsonArray& data) {
    return function + "(" + QString::fromUtf8(QJsonDocument(data).toJson(QJsonDocument::Compact)) + ");";
}

MapView::MapView(QWidget* parent) : QWebEngineView(parent) {
    page()->setBackgroundColor(QColor("#12141a")); // evita el destello blanco al cargar
    QFile file(":/map.html");
    if (file.open(QIODevice::ReadOnly))
        // La URL base da un origen web a la página (los mapas de OSM exigen Referer)
        setHtml(QString::fromUtf8(file.readAll()), QUrl("https://ruta-repostaje.localhost/"));
}

void MapView::drawRoute(const Route& route) {
    QJsonArray points;
    for (const auto& p : route.points) points.append(QJsonArray{p.lat, p.lon});
    page()->runJavaScript(toJs("drawRoute", points));
}

void MapView::drawStations(const std::vector<RouteStation>& stations, const RefuelPlan& plan) {
    QJsonArray list;
    for (const auto& s : stations) {
        bool isStop = false;
        for (const auto& stop : plan.stops) isStop = isStop || stop.station.id == s.station.id;
        const bool isBest = isStop && plan.stops[plan.best].station.id == s.station.id;
        list.append(QJsonObject{{"lat", s.station.position.lat}, {"lon", s.station.position.lon},
                                {"text", s.station.brand + " " + QString::number(s.price, 'f', 3) + " €/l - Horario: " + s.station.horario},
                                {"stop", isStop}, {"best", isBest}, {"open", s.station.isOpen()}});
    }
    page()->runJavaScript(toJs("drawStations", list));
}

void MapView::focusStation(double lat, double lon) {
    page()->runJavaScript(
        QString("focusStation(%1, %2);")
            .arg(lat, 0, 'f', 10)
            .arg(lon, 0, 'f', 10));
}

void MapView::clear() { page()->runJavaScript("clearMap();"); }
