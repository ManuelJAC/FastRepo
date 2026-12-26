#include "domain/Geo.h"
#include <algorithm>
#include <cmath>

double haversineKm(GeoPoint a, GeoPoint b) {
    constexpr double earthRadiusKm = 6371.0;
    constexpr double rad = 3.14159265358979323846 / 180.0;
    const double sinLat = std::sin((b.lat - a.lat) * rad / 2);
    const double sinLon = std::sin((b.lon - a.lon) * rad / 2);
    const double h = sinLat * sinLat
                   + std::cos(a.lat * rad) * std::cos(b.lat * rad) * sinLon * sinLon;
    return 2 * earthRadiusKm * std::asin(std::min(1.0, std::sqrt(h)));
}
