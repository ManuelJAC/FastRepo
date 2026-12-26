#include "domain/Geo.h"
#include <QtTest>

class TestGeo : public QObject {
    Q_OBJECT
private slots:
    void cadizSevillaDistance() { QSKIP("TODO(fase4)"); }
};
QTEST_GUILESS_MAIN(TestGeo)
#include "test_geo.moc"
