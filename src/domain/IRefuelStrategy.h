#pragma once
#include "domain/Models.h"

struct IRefuelStrategy {
    virtual ~IRefuelStrategy() = default;
    virtual RefuelPlan plan(const std::vector<RouteStation>& stations,
                            double routeKm, const Vehicle& vehicle) const = 0;
};
