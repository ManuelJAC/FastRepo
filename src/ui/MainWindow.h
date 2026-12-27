#pragma once
#include "app/RoutePlannerController.h"
#include <QMainWindow>

class MapView;
class QButtonGroup;
class QLineEdit;
class QPushButton;
class QTableWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(RoutePlannerController& controller);
private:
    void onPlanClicked();
    void showPlan(const std::vector<RouteStation>& stations, const RefuelPlan& plan);
    void showError(const QString& message);

    RoutePlannerController& controller_;
    QLineEdit *origin_, *destination_;
    QButtonGroup* fuel_;
    QPushButton* button_;
    QTableWidget* stops_;
    MapView* map_;
    RefuelPlan plan_;
};
