#include "domain/BestPerStretchStrategy.h"
#include <algorithm>
#include <cmath>

// Precio por litro contando el desvío de ida y vuelta. Estimación para un coche medio
// (6 l/100 km) que reposta 40 l: cada km de desvío encarece el litro un 0,3 %.
static double effectivePrice(const RouteStation& s) {
    constexpr double extraPerKm = 2 * 0.06 / 40;
    return s.price * (1 + extraPerKm * s.offsetKm);
}

RefuelPlan BestPerStretchStrategy::plan(const std::vector<RouteStation>& stations,
                                        double routeKm) const {
    RefuelPlan result;
    if (routeKm <= 0 || stretchKm_ <= 0) return result;

    // Tramos iguales de longitud lo más parecida a stretchKm_, sin un resto corto al final
    const int count = std::max(1, int(std::lround(routeKm / stretchKm_)));
    std::vector<const RouteStation*> best(count, nullptr);
    for (const auto& s : stations) {
        if (!s.station.isOpen()) continue;

        const int i = std::clamp(int(s.routeKm / routeKm * count), 0, count - 1);
        if (!best[i] || effectivePrice(s) < effectivePrice(*best[i])) best[i] = &s;
    }
    for (const RouteStation* s : best) {
        if (!s) continue; // tramo sin gasolineras
        result.stops.push_back(*s);
        if (effectivePrice(*s) < effectivePrice(result.stops[result.best]))
            result.best = result.stops.size() - 1;
    }
    return result;
}
