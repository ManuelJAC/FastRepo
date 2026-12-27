#include "domain/StationFilter.h"
#include "domain/Geo.h"
#include <algorithm>
#include <cmath>
#include <limits>

std::vector<RouteStation> StationFilter::alongRoute(const std::vector<GasStation>& stations,
                                                    const Route& route, FuelType fuel,
                                                    double maxOffsetKm) const {
    const auto& pts = route.points;
    if (pts.size() < 2) return {};

    // Kilómetro acumulado de cada punto y rectángulo envolvente
    std::vector<double> km(pts.size(), 0.0);
    double minLat = pts[0].lat, maxLat = minLat, minLon = pts[0].lon, maxLon = minLon;
    for (size_t i = 1; i < pts.size(); ++i) {
        km[i] = km[i - 1] + haversineKm(pts[i - 1], pts[i]);
        minLat = std::min(minLat, pts[i].lat);
        maxLat = std::max(maxLat, pts[i].lat);
        minLon = std::min(minLon, pts[i].lon);
        maxLon = std::max(maxLon, pts[i].lon);
    }
    // Ajusta los kilómetros medidos sobre los puntos a la distancia real de la ruta
    const double scale = km.back() > 0 && route.distanceKm > 0 ? route.distanceKm / km.back() : 1.0;

    constexpr double rad = 3.14159265358979323846 / 180.0;
    constexpr double kmPerDegree = 6371.0 * rad;
    const double latMargin = maxOffsetKm / kmPerDegree;

    std::vector<RouteStation> result;
    for (const auto& station : stations) {
        const auto price = station.priceFor(fuel);
        if (!price) continue;
        const GeoPoint p = station.position;
        const double kmPerLonDegree = kmPerDegree * std::cos(p.lat * rad);
        const double lonMargin = maxOffsetKm / kmPerLonDegree;
        if (p.lat < minLat - latMargin || p.lat > maxLat + latMargin
            || p.lon < minLon - lonMargin || p.lon > maxLon + lonMargin) continue;

        // Proyección sobre cada tramo, en un plano local (km) centrado en la gasolinera
        double bestOffset = std::numeric_limits<double>::max(), bestKm = 0;
        for (size_t i = 1; i < pts.size(); ++i) {
            const GeoPoint a = pts[i - 1], b = pts[i];
            if (std::max(a.lat, b.lat) < p.lat - latMargin
                || std::min(a.lat, b.lat) > p.lat + latMargin) continue;
            const double ax = (a.lon - p.lon) * kmPerLonDegree, ay = (a.lat - p.lat) * kmPerDegree;
            const double dx = (b.lon - a.lon) * kmPerLonDegree, dy = (b.lat - a.lat) * kmPerDegree;
            const double length2 = dx * dx + dy * dy;
            const double t = length2 > 0
                ? std::clamp(-(ax * dx + ay * dy) / length2, 0.0, 1.0) : 0.0;
            const double offset = std::hypot(ax + t * dx, ay + t * dy);
            if (offset < bestOffset) {
                bestOffset = offset;
                bestKm = km[i - 1] + t * (km[i] - km[i - 1]);
            }
        }
        if (bestOffset <= maxOffsetKm)
            result.push_back({station, bestKm * scale, bestOffset, *price});
    }
    std::sort(result.begin(), result.end(),
              [](const RouteStation& a, const RouteStation& b) { return a.routeKm < b.routeKm; });
    return result;
}

//Funcion para limitar la lista de gasolineras a las que tienen un precio menor o igual al de las gasolineras recomendadas por el plan

std::vector<RouteStation> StationFilter::upToStopsPrice(const std::vector<RouteStation>& stations,
                                                        const RefuelPlan& plan) const {
    double maxPrice = 0;
    for (const auto& stop : plan.stops) maxPrice = std::max(maxPrice, stop.price);

    std::vector<RouteStation> result;
    for (const auto& s : stations)
        if (s.price <= maxPrice) result.push_back(s);
    return result;
}
