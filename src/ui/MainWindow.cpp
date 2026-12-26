#include "ui/MainWindow.h"
#include "ui/MapView.h"
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QStatusBar>

MainWindow::MainWindow(RoutePlannerController& controller) : controller_(controller) {
    auto* central = new QWidget;
    auto* layout = new QHBoxLayout(central);
    auto* form = new QFormLayout;
    auto spin = [](double value, double max) {
        auto* box = new QDoubleSpinBox;
        box->setRange(0, max);
        box->setValue(value);
        return box;
    };
    const Vehicle d;
    form->addRow("Origen", origin_ = new QLineEdit("Cádiz"));
    form->addRow("Destino", destination_ = new QLineEdit("Sevilla"));
    form->addRow("Combustible", fuel_ = new QComboBox);
    fuel_->addItems({"Gasóleo A", "Gasolina 95"});
    form->addRow("Depósito (l)", tank_ = spin(d.tankLitres, 200));
    form->addRow("Consumo (l/100 km)", consumption_ = spin(d.litresPer100km, 50));
    form->addRow("Nivel actual (l)", current_ = spin(d.currentLitres, 200));
    form->addRow("Reserva (l)", reserve_ = spin(d.reserveLitres, 50));
    form->addRow(button_ = new QPushButton("Calcular ruta"));
    layout->addLayout(form);
    layout->addWidget(map_ = new MapView, 1);
    setCentralWidget(central);
    resize(1100, 700);
    setWindowTitle("Ruta de repostaje");
    // TODO(fase6): tabla de paradas y guardar el vehículo con QSettings

    connect(button_, &QPushButton::clicked, this, &MainWindow::onPlanClicked);
    connect(&controller_, &RoutePlannerController::routeReady, map_, &MapView::drawRoute);
    connect(&controller_, &RoutePlannerController::planReady, this, &MainWindow::showPlan);
    connect(&controller_, &RoutePlannerController::failed, this, &MainWindow::showError);
}

void MainWindow::onPlanClicked() {
    button_->setEnabled(false);
    statusBar()->showMessage("Calculando...");
    map_->clear();
    controller_.planTrip(origin_->text(), destination_->text(), readVehicle());
}

Vehicle MainWindow::readVehicle() const {
    return {fuel_->currentIndex() == 0 ? FuelType::DieselA : FuelType::Gasoline95,
            tank_->value(), consumption_->value(), current_->value(), reserve_->value()};
}

void MainWindow::showPlan(const std::vector<RouteStation>& stations, const RefuelPlan& plan) {
    button_->setEnabled(true);
    map_->drawStations(stations, plan);
    statusBar()->showMessage(plan.feasible
        ? "Coste: " + QString::number(plan.totalCost, 'f', 2) + " €"
        : plan.message);
}

void MainWindow::showError(const QString& message) {
    button_->setEnabled(true);
    statusBar()->showMessage(message);
}
