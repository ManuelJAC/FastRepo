#pragma once
#include "services/HttpClient.h"

class OsrmRouteProvider : public IRouteProvider {
public:
    OsrmRouteProvider(HttpClient& http, const QString& baseUrl) : http_(http), baseUrl_(baseUrl) {}
    void route(GeoPoint from, GeoPoint to, Ok<Route> ok, Fail fail) override;
private:
    HttpClient& http_;
    QString baseUrl_;
};
