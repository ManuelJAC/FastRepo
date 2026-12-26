#pragma once
#include "services/HttpClient.h"

class NominatimGeocoder : public IGeocoder {
public:
    NominatimGeocoder(HttpClient& http, const QString& baseUrl) : http_(http), baseUrl_(baseUrl) {}
    void geocode(const QString& place, Ok<GeoPoint> ok, Fail fail) override;
private:
    HttpClient& http_;
    QString baseUrl_;
};
