#include "app/RoutePlannerController.h"
#include <QTimer>

RoutePlannerController::RoutePlannerController(IGeocoder& geocoder, IRouteProvider& router,
        IStationRepository& repository, IRefuelStrategy& strategy)
    : geocoder_(geocoder), router_(router), repository_(repository), strategy_(strategy) {}

void RoutePlannerController::planTrip(const QString& origin, const QString& destination,
                                      const Vehicle& vehicle) {
    const Fail fail = [this](QString message) { emit failed(message); };
    geocoder_.geocode(origin, [=](GeoPoint from) {
        // Nominatim: máximo 1 petición por segundo
        QTimer::singleShot(1100, this, [=] {
            geocoder_.geocode(destination, [=](GeoPoint to) {
                router_.route(from, to, [=](Route route) {
                    emit routeReady(route);
                    repository_.stations([=](std::vector<GasStation> all) {
                        // TODO(fase4): leer max_offset_km de la configuración
                        const auto near = filter_.alongRoute(all, route, vehicle.fuel, 2.0);
                        emit planReady(near, strategy_.plan(near, route.distanceKm, vehicle));
                    }, fail);
                }, fail);
            }, fail);
        });
    }, fail);
}
