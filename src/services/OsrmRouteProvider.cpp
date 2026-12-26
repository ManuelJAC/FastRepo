#include "services/OsrmRouteProvider.h"

void OsrmRouteProvider::route(GeoPoint, GeoPoint, Ok<Route>, Fail fail) {
    // TODO(fase2): lon,lat;lon,lat?overview=full&geometries=geojson
    fail("Cálculo de ruta pendiente de implementar");
}
