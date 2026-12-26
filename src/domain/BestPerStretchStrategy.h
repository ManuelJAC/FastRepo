#pragma once
#include "domain/IRefuelStrategy.h"

// Divide la ruta en tramos y recomienda la mejor gasolinera de cada uno
class BestPerStretchStrategy : public IRefuelStrategy {
public:
    explicit BestPerStretchStrategy(double stretchKm = 40) : stretchKm_(stretchKm) {}
    RefuelPlan plan(const std::vector<RouteStation>& stations, double routeKm) const override;
private:
    double stretchKm_;
};
