#pragma once
#include <QString>
#include <optional>
#include <vector>

enum class FuelType { DieselA, Gasoline95, Gasoline98 };

struct GeoPoint { double lat = 0, lon = 0; };

struct GasStation {
    QString id, brand, address;
    GeoPoint position;
    std::optional<double> dieselA, gasoline95, gasoline98;
    std::optional<double> priceFor(FuelType f) const {
        switch (f) {
            case FuelType::DieselA: return dieselA;
            case FuelType::Gasoline95: return gasoline95;
            case FuelType::Gasoline98: return gasoline98;
        }
        return std::nullopt;
    }
};

struct Route {
    std::vector<GeoPoint> points;
    double distanceKm = 0, durationMin = 0;
};

struct RouteStation {
    GasStation station;
    double routeKm = 0, offsetKm = 0, price = 0;
};

struct RefuelPlan {
    std::vector<RouteStation> stops; // gasolineras recomendadas, por kilómetro
    size_t best = 0;                 // índice en stops de la mejor de toda la ruta
};
