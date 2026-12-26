#pragma once
#include "services/HttpClient.h"

class NominatimGeocoder : public IGeocoder {
public:
    explicit NominatimGeocoder(HttpClient& http) : http_(http) {}
    void geocode(const QString& place, Ok<GeoPoint> ok, Fail fail) override;
private:
    HttpClient& http_;
};
