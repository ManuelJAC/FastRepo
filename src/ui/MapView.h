#pragma once
#include "domain/Models.h"
#include <QWebEngineView>

class MapView : public QWebEngineView {
    Q_OBJECT
public:
    explicit MapView(QWidget* parent = nullptr);
    void drawRoute(const Route& route);
    void drawStations(const std::vector<RouteStation>& stations, const RefuelPlan& plan);
    void clear();
    void focusStation(double lat, double lon);
};
