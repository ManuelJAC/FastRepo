#include "domain/BestPerStretchStrategy.h"
#include <QtTest>

static RouteStation at(const char* id, double km, double price, double offsetKm = 0) {
    RouteStation s;
    s.station.id = id;
    s.routeKm = km;
    s.offsetKm = offsetKm;
    s.price = price;
    return s;
}
static QStringList ids(const RefuelPlan& plan) {
    QStringList result;
    for (const auto& s : plan.stops) result << s.station.id;
    return result;
}

class TestOptimizer : public QObject {
    Q_OBJECT
private slots:
    void bestOfEachStretch() {
        const auto plan = BestPerStretchStrategy(40).plan(
            {at("a", 5, 1.6), at("b", 30, 1.5), at("c", 50, 1.3), at("d", 70, 1.4),
             at("e", 90, 1.45)}, 120);
        QCOMPARE(ids(plan), QStringList({"b", "c", "e"}));
        QCOMPARE(plan.best, size_t(1));
    }
    void skipsStretchWithoutStations() {
        const auto plan = BestPerStretchStrategy(40).plan({at("a", 10, 1.5), at("b", 110, 1.4)}, 120);
        QCOMPARE(ids(plan), QStringList({"a", "b"}));
    }
    void shortRouteAndRouteEnds() {
        QCOMPARE(ids(BestPerStretchStrategy(40).plan({at("a", 0, 1.5), at("b", 10, 1.4)}, 10)),
                 QStringList({"b"}));
    }
    void noStations() {
        QVERIFY(BestPerStretchStrategy(40).plan({}, 200).stops.empty());
        QVERIFY(BestPerStretchStrategy(40).plan({at("a", 0, 1.5)}, 0).stops.empty());
    }
    void detourCanOutweighLowerPrice() {
        const BestPerStretchStrategy strategy(40);
        QCOMPARE(ids(strategy.plan({at("en ruta", 10, 1.500), at("desviada", 20, 1.495, 2.0)}, 40)),
                 QStringList({"en ruta"}));
        QCOMPARE(ids(strategy.plan({at("en ruta", 10, 1.500), at("desviada", 20, 1.450, 2.0)}, 40)),
                 QStringList({"desviada"}));
    }
};
QTEST_GUILESS_MAIN(TestOptimizer)
#include "test_optimizer.moc"
