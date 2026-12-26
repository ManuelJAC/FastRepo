#include "domain/GreedyRefuelStrategy.h"
#include <limits>

// Combinación de paradas de menor coste. En cada parada se compra lo justo para llegar
// a la siguiente (o al destino), contando el desvío de ida y vuelta a cada gasolinera.
// Vehicle no tiene capacidad de depósito, así que no se limita cuánto se puede cargar.
RefuelPlan GreedyRefuelStrategy::plan(const std::vector<RouteStation>& stations,
                                      double routeKm, const Vehicle& vehicle) const {
    RefuelPlan result;
    if (vehicle.litresFor(routeKm) <= vehicle.currentLitres) {
        result.feasible = true;
        result.message = "Llegas al destino sin repostar";
        return result;
    }

    const size_t n = stations.size(); // el índice n representa el destino
    constexpr double infinity = std::numeric_limits<double>::max();
    // Litros para ir de la gasolinera i a la j (o al destino)
    const auto litresBetween = [&](size_t i, size_t j) {
        const double endKm = j == n ? routeKm : stations[j].routeKm + stations[j].offsetKm;
        return vehicle.litresFor(endKm - stations[i].routeKm + stations[i].offsetKm);
    };

    // best[i]: coste mínimo hasta el destino si se llega a i con el depósito vacío
    std::vector<double> best(n + 1, infinity);
    std::vector<size_t> next(n + 1, n);
    best[n] = 0;
    for (size_t i = n; i-- > 0;) {
        for (size_t j = i + 1; j <= n; ++j) {
            const double cost = stations[i].price * litresBetween(i, j) + best[j];
            if (cost < best[i]) { best[i] = cost; next[i] = j; }
        }
    }

    // Primera parada: alcanzable con lo que hay, y descontando lo que sobra al llegar
    double bestTotal = infinity, firstLitres = 0;
    size_t first = n, second = n;
    for (size_t i = 0; i < n; ++i) {
        const double left = vehicle.currentLitres
            - vehicle.litresFor(stations[i].routeKm + stations[i].offsetKm);
        if (left < 0) continue;
        for (size_t j = i + 1; j <= n; ++j) {
            const double litres = litresBetween(i, j) - left;
            if (litres <= 0) continue; // j se alcanza sin parar en i
            const double cost = stations[i].price * litres + best[j];
            if (cost < bestTotal) {
                bestTotal = cost;
                firstLitres = litres;
                first = i;
                second = j;
            }
        }
    }
    if (first == n) {
        result.message = "No hay gasolineras alcanzables con el combustible actual";
        return result;
    }

    result.feasible = true;
    result.totalCost = bestTotal;
    result.stops.push_back({stations[first], firstLitres, firstLitres * stations[first].price});
    for (size_t i = second; i != n; i = next[i]) {
        const double litres = litresBetween(i, next[i]);
        result.stops.push_back({stations[i], litres, litres * stations[i].price});
    }
    return result;
}
