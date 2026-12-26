#include "domain/GreedyRefuelStrategy.h"
#include <QtTest>

class TestOptimizer : public QObject {
    Q_OBJECT
private slots:
    void noStopNeeded() { QSKIP("TODO(fase5)"); }
};
QTEST_GUILESS_MAIN(TestOptimizer)
#include "test_optimizer.moc"
