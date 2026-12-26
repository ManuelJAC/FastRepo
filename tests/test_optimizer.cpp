#include "domain/GreedyRefuelStrategy.h"
#include <QtTest>

static RouteStation at(const char* id, double km, double price, double offsetKm = 0) {
    RouteStation s;
    s.station.id = id;
    s.routeKm = km;
    s.offsetKm = offsetKm;
    s.price = price;
    return s;
}
// 10 l/100 km y 10 litros: autonomía de 100 km
static const Vehicle car{FuelType::DieselA, 10, 10};

class TestOptimizer : public QObject {
    Q_OBJECT
private slots:
    void noStopNeeded() {
        const auto plan = GreedyRefuelStrategy().plan({at("a", 50, 1.0)}, 90, car);
        QVERIFY(plan.feasible);
        QVERIFY(plan.stops.empty());
    }
    void unreachable() {
        QVERIFY(!GreedyRefuelStrategy().plan({at("a", 150, 1.0)}, 200, car).feasible);
        QVERIFY(!GreedyRefuelStrategy().plan({}, 200, car).feasible);
    }
    void buysJustEnoughToReachCheaperStation() {
        const auto plan = GreedyRefuelStrategy().plan(
            {at("cara", 40, 2.0), at("media", 80, 1.5), at("barata", 200, 1.0)}, 300, car);
        QCOMPARE(plan.stops.size(), size_t(2));
        QCOMPARE(plan.stops[0].where.station.id, QString("media"));
        QCOMPARE(plan.stops[0].litres, 10.0);
        QCOMPARE(plan.stops[1].where.station.id, QString("barata"));
        QCOMPARE(plan.stops[1].litres, 10.0);
        QCOMPARE(plan.totalCost, 25.0);
    }
    void detourCanOutweighLowerPrice() {
        const auto plan = GreedyRefuelStrategy().plan(
            {at("en ruta", 50, 1.50), at("desviada", 60, 1.49, 2.0)}, 120, car);
        QCOMPARE(plan.stops.size(), size_t(1));
        QCOMPARE(plan.stops[0].where.station.id, QString("en ruta"));
    }
};
QTEST_GUILESS_MAIN(TestOptimizer)
#include "test_optimizer.moc"
