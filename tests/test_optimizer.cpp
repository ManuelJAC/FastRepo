#include "domain/BestPerStretchStrategy.h"
#include "domain/StationFilter.h"
#include <QtTest>

static RouteStation at(const char* id, double km, double price, double offsetKm = 0) {
    RouteStation s;
    s.station.id = id;
    s.routeKm = km;
    s.offsetKm = offsetKm;
    s.price = price;
    s.station.horario = "L-D: 24H";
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
    void hidesStationsAboveMostExpensiveStop() {
        const std::vector<RouteStation> stations{at("a", 5, 1.6), at("b", 30, 1.5), at("c", 50, 1.3),
                                                 at("d", 70, 1.4), at("e", 75, 1.5), at("f", 78, 1.51)};
        const auto plan = BestPerStretchStrategy(40).plan(stations, 80);
        QCOMPARE(ids(plan), QStringList({"b", "c"})); // límite: 1,5
        QStringList shown;
        for (const auto& s : StationFilter().upToStopsPrice(stations, plan)) shown << s.station.id;
        QCOMPARE(shown, QStringList({"b", "c", "d", "e"}));
        QVERIFY(StationFilter().upToStopsPrice({}, RefuelPlan{}).empty());
    }
    void skipsClosedStations() {
        RouteStation closed = at("cerrada", 30, 1.1);
        closed.station.horario = "L-V: 08:00-14:00";
        QCOMPARE(ids(BestPerStretchStrategy(40).plan({closed, at("abierta", 35, 1.5)}, 40)),
                 QStringList({"abierta"}));
    }
};
QTEST_GUILESS_MAIN(TestOptimizer)
#include "test_optimizer.moc"
