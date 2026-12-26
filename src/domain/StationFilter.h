#pragma once
#include "domain/Models.h"

class StationFilter {
public:
    // Gasolineras cercanas a la ruta, ordenadas por kilómetro
    std::vector<RouteStation> alongRoute(const std::vector<GasStation>& stations,
                                         const Route& route, FuelType fuel,
                                         double maxOffsetKm) const;
};
