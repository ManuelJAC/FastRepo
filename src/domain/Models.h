#pragma once
#include <QString>
#include <optional>
#include <vector>

enum class FuelType { DieselA, Gasoline95 };

struct GeoPoint { double lat = 0, lon = 0; };

struct GasStation {
    QString id, brand, address;
    GeoPoint position;
    std::optional<double> dieselA, gasoline95;
    std::optional<double> priceFor(FuelType f) const {
        return f == FuelType::DieselA ? dieselA : gasoline95;
    }
};

struct Vehicle {
    FuelType fuel = FuelType::DieselA;
    double tankLitres = 50, litresPer100km = 5.5, currentLitres = 15, reserveLitres = 5;
    double litresFor(double km) const { return km * litresPer100km / 100.0; }
};

struct Route {
    std::vector<GeoPoint> points;
    double distanceKm = 0, durationMin = 0;
};

struct RouteStation {
    GasStation station;
    double routeKm = 0, offsetKm = 0, price = 0;
};

struct RefuelStop {
    RouteStation where;
    double litres = 0, cost = 0;
};

struct RefuelPlan {
    bool feasible = false;
    std::vector<RefuelStop> stops;
    double totalCost = 0;
    QString message;
};
