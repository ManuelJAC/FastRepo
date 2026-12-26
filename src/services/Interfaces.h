#pragma once
#include "domain/Models.h"
#include <functional>

template <class T> using Ok = std::function<void(T)>;
using Fail = std::function<void(QString)>;

struct IGeocoder {
    virtual ~IGeocoder() = default;
    virtual void geocode(const QString& place, Ok<GeoPoint> ok, Fail fail) = 0;
};
struct IRouteProvider {
    virtual ~IRouteProvider() = default;
    virtual void route(GeoPoint from, GeoPoint to, Ok<Route> ok, Fail fail) = 0;
};
struct IStationRepository {
    virtual ~IStationRepository() = default;
    virtual void stations(Ok<std::vector<GasStation>> ok, Fail fail) = 0;
};
