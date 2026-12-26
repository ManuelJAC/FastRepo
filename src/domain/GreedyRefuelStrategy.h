#pragma once
#include "domain/IRefuelStrategy.h"

class GreedyRefuelStrategy : public IRefuelStrategy {
public:
    RefuelPlan plan(const std::vector<RouteStation>& stations,
                    double routeKm, const Vehicle& vehicle) const override;
};
