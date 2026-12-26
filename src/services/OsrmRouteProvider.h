#pragma once
#include "services/HttpClient.h"

class OsrmRouteProvider : public IRouteProvider {
public:
    explicit OsrmRouteProvider(HttpClient& http) : http_(http) {}
    void route(GeoPoint from, GeoPoint to, Ok<Route> ok, Fail fail) override;
private:
    HttpClient& http_;
};
