#include "domain/GreedyRefuelStrategy.h"

RefuelPlan GreedyRefuelStrategy::plan(const std::vector<RouteStation>&,
                                      double, const Vehicle&) const {
    // TODO(fase5): ver el diagrama de actividad del documento
    RefuelPlan result;
    result.message = "Optimizador pendiente de implementar";
    return result;
}
