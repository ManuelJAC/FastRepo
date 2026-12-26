#include "services/OsrmRouteProvider.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

void OsrmRouteProvider::route(GeoPoint from, GeoPoint to, Ok<Route> ok, Fail fail) {
    const auto lonLat = [](GeoPoint p) {
        return QString::number(p.lon, 'f', 6) + "," + QString::number(p.lat, 'f', 6);
    };
    const QUrl url(baseUrl_ + lonLat(from) + ";" + lonLat(to) + "?overview=full&geometries=geojson");
    http_.get(url, [ok, fail](const QByteArray& data) {
        const QJsonArray routes = QJsonDocument::fromJson(data).object()["routes"].toArray();
        if (routes.isEmpty()) {
            fail("No se ha encontrado una ruta por carretera");
            return;
        }
        const QJsonObject best = routes.first().toObject();
        Route route;
        route.distanceKm = best["distance"].toDouble() / 1000.0;
        route.durationMin = best["duration"].toDouble() / 60.0;
        const QJsonArray points = best["geometry"].toObject()["coordinates"].toArray();
        route.points.reserve(points.size());
        for (const auto& value : points) {
            const QJsonArray p = value.toArray(); // GeoJSON: [lon, lat]
            route.points.push_back({p[1].toDouble(), p[0].toDouble()});
        }
        ok(route);
    }, fail);
}
