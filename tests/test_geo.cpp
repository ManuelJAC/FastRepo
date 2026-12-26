#include "domain/Geo.h"
#include "domain/StationFilter.h"
#include <QtTest>

class TestGeo : public QObject {
    Q_OBJECT
private slots:
    void cadizSevillaDistance() {
        const double km = haversineKm({36.5297, -6.2927}, {37.3886, -5.9823});
        QVERIFY2(km > 98 && km < 100, qPrintable(QString::number(km)));
    }
    void filtersAndSortsStations() {
        Route route;
        route.points = {{37.0, -6.0}, {38.0, -6.0}};
        route.distanceKm = haversineKm(route.points[0], route.points[1]);
        const auto station = [](const char* id, double lat, double lon, std::optional<double> diesel) {
            GasStation s;
            s.id = id;
            s.position = {lat, lon};
            s.dieselA = diesel;
            return s;
        };
        const auto near = StationFilter().alongRoute(
            {station("segunda", 37.75, -6.01, 1.5), station("primera", 37.25, -6.0, 1.4),
             station("lejos", 37.5, -6.1, 1.0), station("sin precio", 37.5, -6.0, std::nullopt)},
            route, FuelType::DieselA, 2.0);
        QCOMPARE(near.size(), size_t(2));
        QCOMPARE(near[0].station.id, QString("primera"));
        QCOMPARE(near[1].station.id, QString("segunda"));
        QVERIFY(std::abs(near[0].routeKm - route.distanceKm / 4) < 0.1);
        QVERIFY(std::abs(near[1].offsetKm - 0.88) < 0.02);
    }
};
QTEST_GUILESS_MAIN(TestGeo)
#include "test_geo.moc"
