#include "app/RoutePlannerController.h"
#include <QTimer>

RoutePlannerController::RoutePlannerController(IGeocoder& geocoder, IRouteProvider& router,
        IStationRepository& repository, const IRefuelStrategy& strategy, double maxOffsetKm)
    : geocoder_(geocoder), router_(router), repository_(repository), strategy_(strategy),
      maxOffsetKm_(maxOffsetKm) {}

void RoutePlannerController::planTrip(const QString& origin, const QString& destination,
                                      FuelType fuel) {
    const Fail fail = [this](QString message) { emit failed(message); };
    geocoder_.geocode(origin, [=](GeoPoint from) {
        // Nominatim: máximo 1 petición por segundo
        QTimer::singleShot(1100, this, [=] {
            geocoder_.geocode(destination, [=](GeoPoint to) {
                router_.route(from, to, [=](Route route) {
                    emit routeReady(route);
                    repository_.stations([=](std::vector<GasStation> all) {
                        const auto near = filter_.alongRoute(all, route, fuel, maxOffsetKm_);
                        const auto plan = strategy_.plan(near, route.distanceKm);
                        emit planReady(filter_.upToStopsPrice(near, plan), plan);
                    }, fail);
                }, fail);
            }, fail);
        });
    }, fail);
}
