#include "services/MineturStationRepository.h"
#include <QtTest>

class TestParser : public QObject {
    Q_OBJECT
private slots:
    void parsesCommaDecimals() { QSKIP("TODO(fase1)"); }
};
QTEST_GUILESS_MAIN(TestParser)
#include "test_parser.moc"
