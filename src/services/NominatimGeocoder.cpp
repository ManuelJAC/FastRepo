#include "services/NominatimGeocoder.h"

void NominatimGeocoder::geocode(const QString&, Ok<GeoPoint>, Fail fail) {
    // TODO(fase2): pedir ?format=json&limit=1&q=... y leer "lat" y "lon"
    fail("Geocodificación pendiente de implementar");
}
