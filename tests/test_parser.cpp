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
    void splitsSchedule() {
        GasStation s;
        s.horario = "L-D: 07:00-22:00";
        MineturStationRepository::parseDate(s);
        QCOMPARE(s.day, QString("L-D"));
        QCOMPARE(s.time, QString("07:00-22:00"));
    }
    void checksOpening_data() {
        QTest::addColumn<QString>("horario");
        QTest::addColumn<int>("day"); // 1 = lunes ... 7 = domingo
        QTest::addColumn<QString>("time");
        QTest::addColumn<bool>("open");
        QTest::newRow("dentro") << "L-D: 07:00-22:00" << 7 << "12:00" << true;
        QTest::newRow("apertura") << "L-D: 07:00-22:00" << 1 << "07:00" << true;
        QTest::newRow("cierre") << "L-D: 07:00-22:00" << 1 << "22:00" << false;
        QTest::newRow("domingo cerrado") << "L-S: 07:00-22:00" << 7 << "12:00" << false;
        QTest::newRow("sabado abierto") << "L-S: 07:00-22:00" << 6 << "12:00" << true;
        QTest::newRow("24H") << "L-D: 24H" << 3 << "03:00" << true;
        QTest::newRow("segundo tramo") << "L-V: 06:00-22:00; S-D: 09:00-14:00" << 7 << "10:00" << true;
        QTest::newRow("segundo tramo cerrado") << "L-V: 06:00-22:00; S-D: 09:00-14:00" << 7 << "15:00" << false;
        QTest::newRow("pausa") << "L-V: 07:00-13:00 y 15:00-20:00" << 2 << "14:00" << false;
        QTest::newRow("tarde") << "L-V: 07:00-13:00 y 15:00-20:00" << 2 << "16:00" << true;
        QTest::newRow("hasta medianoche") << "L-D: 06:00-00:00" << 2 << "23:30" << true;
        QTest::newRow("madrugada del sabado") << "V: 22:00-06:00" << 6 << "03:00" << true;
        QTest::newRow("madrugada del viernes") << "V: 22:00-06:00" << 5 << "03:00" << false;
        QTest::newRow("sin horario") << "" << 2 << "12:00" << false;
    }
    void checksOpening() {
        QFETCH(QString, horario);
        QFETCH(int, day);
        QFETCH(QString, time);
        QFETCH(bool, open);
        GasStation s;
        s.horario = horario;
        // El 1 de enero de 2024 fue lunes
        QCOMPARE(s.isOpen(QDateTime(QDate(2024, 1, day), QTime::fromString(time, "HH:mm"))), open);
    }
};
QTEST_GUILESS_MAIN(TestParser)
#include "test_parser.moc"
