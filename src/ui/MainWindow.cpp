#include "ui/MainWindow.h"
#include "ui/MapView.h"
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QStatusBar>
#include <QTableWidget>
#include <QVBoxLayout>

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
    form->addRow("Origen", origin_ = new QLineEdit);
    origin_->setPlaceholderText("Ej.: Cádiz");
    form->addRow("Destino", destination_ = new QLineEdit);
    destination_->setPlaceholderText("Ej.: Sevilla");
    form->addRow("Combustible", fuel_ = new QComboBox);
    fuel_->addItem("Gasóleo A", int(FuelType::DieselA));
    fuel_->addItem("Gasolina 95", int(FuelType::Gasoline95));
    fuel_->addItem("Gasolina 98", int(FuelType::Gasoline98));
    form->addRow("Consumo (l/100 km)", consumption_ = spin(d.litresPer100km, 50));
    form->addRow("Nivel actual (l)", current_ = spin(d.currentLitres, 200));
    form->addRow(button_ = new QPushButton("Calcular ruta"));

    stops_ = new QTableWidget(0, 5);
    stops_->setHorizontalHeaderLabels({"Km", "Gasolinera", "€/l", "Litros", "Coste"});
    stops_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    stops_->verticalHeader()->hide();
    stops_->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    stops_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);

    auto* side = new QWidget;
    side->setFixedWidth(420);
    auto* sideLayout = new QVBoxLayout(side);
    sideLayout->addLayout(form);
    sideLayout->addWidget(stops_, 1);
    layout->addWidget(side);
    layout->addWidget(map_ = new MapView, 1);
    setCentralWidget(central);
    resize(1100, 700);
    setWindowTitle("Ruta de repostaje");
    // TODO(fase6): guardar el vehículo con QSettings

    connect(button_, &QPushButton::clicked, this, &MainWindow::onPlanClicked);
    connect(&controller_, &RoutePlannerController::routeReady, map_, &MapView::drawRoute);
    connect(&controller_, &RoutePlannerController::planReady, this, &MainWindow::showPlan);
    connect(&controller_, &RoutePlannerController::failed, this, &MainWindow::showError);
}

void MainWindow::onPlanClicked() {
    const QString origin = origin_->text().trimmed(), destination = destination_->text().trimmed();
    if (origin.isEmpty() || destination.isEmpty()) {
        statusBar()->showMessage("Escribe un origen y un destino");
        return;
    }
    button_->setEnabled(false);
    statusBar()->showMessage("Calculando...");
    map_->clear();
    stops_->setRowCount(0);
    controller_.planTrip(origin, destination, readVehicle());
}

Vehicle MainWindow::readVehicle() const {
    return {static_cast<FuelType>(fuel_->currentData().toInt()),
            consumption_->value(), current_->value()};
}

void MainWindow::showPlan(const std::vector<RouteStation>& stations, const RefuelPlan& plan) {
    button_->setEnabled(true);
    map_->drawStations(stations, plan);
    stops_->setRowCount(int(plan.stops.size()));
    for (int row = 0; row < stops_->rowCount(); ++row) {
        const RefuelStop& stop = plan.stops[row];
        const GasStation& station = stop.where.station;
        const QStringList cells{QString::number(stop.where.routeKm, 'f', 0),
                                station.brand + " - " + station.address,
                                QString::number(stop.where.price, 'f', 3),
                                QString::number(stop.litres, 'f', 1),
                                QString::number(stop.cost, 'f', 2) + " €"};
        for (int column = 0; column < cells.size(); ++column) {
            auto* item = new QTableWidgetItem(cells[column]);
            item->setToolTip(cells[column]);
            stops_->setItem(row, column, item);
        }
    }
    statusBar()->showMessage(plan.stops.empty()
        ? plan.message
        : "Coste: " + QString::number(plan.totalCost, 'f', 2) + " €");
}

void MainWindow::showError(const QString& message) {
    button_->setEnabled(true);
    statusBar()->showMessage(message);
}
