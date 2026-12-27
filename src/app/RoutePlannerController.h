#pragma once
#include "domain/IRefuelStrategy.h"
#include "domain/StationFilter.h"
#include "services/Interfaces.h"
#include <QObject>

class RoutePlannerController : public QObject {
    Q_OBJECT
public:
    RoutePlannerController(IGeocoder& geocoder, IRouteProvider& router,
                           IStationRepository& repository, const IRefuelStrategy& strategy,
                           double maxOffsetKm);
    void planTrip(const QString& origin, const QString& destination, FuelType fuel);
signals:
    void routeReady(const Route& route);
    void planReady(const std::vector<RouteStation>& stations, const RefuelPlan& plan);
    void failed(const QString& message);
private:
    IGeocoder& geocoder_;
    IRouteProvider& router_;
    IStationRepository& repository_;
    const IRefuelStrategy& strategy_;
    StationFilter filter_;
    double maxOffsetKm_;
};
