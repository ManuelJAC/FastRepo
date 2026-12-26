#include "services/MineturStationRepository.h"
#include <QFile>
#include <QtTest>

class TestParser : public QObject {
    Q_OBJECT
private slots:
    void parsesCommaDecimals() {
        QCOMPARE(MineturStationRepository::parseDecimal("1,459").value(), 1.459);
        QVERIFY(!MineturStationRepository::parseDecimal(""));
    }
    void parsesSample() {
        QFile file(TEST_DATA_DIR "/stations_sample.json");
        QVERIFY(file.open(QIODevice::ReadOnly));
        const auto stations = MineturStationRepository::parse(file.readAll());
        QCOMPARE(stations.size(), size_t(1));
        QCOMPARE(stations[0].brand, QString("EJEMPLO"));
        QCOMPARE(stations[0].position.lon, -6.29);
        QCOMPARE(stations[0].dieselA.value(), 1.459);
        QVERIFY(!stations[0].gasoline95);
    }
};
QTEST_GUILESS_MAIN(TestParser)
#include "test_parser.moc"
