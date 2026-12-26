#include "domain/StationFilter.h"

std::vector<RouteStation> StationFilter::alongRoute(const std::vector<GasStation>&,
                                                    const Route&, FuelType, double) const {
    // TODO(fase4): rectángulo envolvente, proyección sobre cada tramo y orden por km
    return {};
}
