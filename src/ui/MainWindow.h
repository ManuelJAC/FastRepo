#pragma once
#include "app/RoutePlannerController.h"
#include <QMainWindow>

class MapView;
class QComboBox;
class QDoubleSpinBox;
class QLineEdit;
class QPushButton;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(RoutePlannerController& controller);
private:
    void onPlanClicked();
    Vehicle readVehicle() const;
    void showPlan(const std::vector<RouteStation>& stations, const RefuelPlan& plan);
    void showError(const QString& message);

    RoutePlannerController& controller_;
    QLineEdit *origin_, *destination_;
    QComboBox* fuel_;
    QDoubleSpinBox *tank_, *consumption_, *current_, *reserve_;
    QPushButton* button_;
    MapView* map_;
};
