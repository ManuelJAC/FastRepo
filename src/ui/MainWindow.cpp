#include "ui/MainWindow.h"
#include "ui/MapView.h"
#include <QComboBox>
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
    form->addRow("Origen", origin_ = new QLineEdit);
    origin_->setPlaceholderText("Ej.: Cádiz");
    form->addRow("Destino", destination_ = new QLineEdit);
    destination_->setPlaceholderText("Ej.: Sevilla");
    form->addRow("Combustible", fuel_ = new QComboBox);
    fuel_->addItem("Gasóleo A", int(FuelType::DieselA));
    fuel_->addItem("Gasolina 95", int(FuelType::Gasoline95));
    fuel_->addItem("Gasolina 98", int(FuelType::Gasoline98));
    form->addRow(button_ = new QPushButton("Calcular ruta"));

    stops_ = new QTableWidget(0, 4);
    stops_->setHorizontalHeaderLabels({"Km", "Gasolinera", "€/l", "Desvío"});
    stops_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    stops_->verticalHeader()->hide();
    stops_->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    stops_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);

    connect(stops_, &QTableWidget::cellClicked, this,
        [this](int row, int) {
            if (row < 0 || row >= int(plan_.stops.size()))
                return;

            const RouteStation& selected = plan_.stops[row];
            map_->focusStation(selected.station.position.lat,
                               selected.station.position.lon);
        });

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
    // TODO(fase6): guardar el combustible con QSettings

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
    controller_.planTrip(origin, destination, static_cast<FuelType>(fuel_->currentData().toInt()));
}

void MainWindow::showPlan(const std::vector<RouteStation>& stations, const RefuelPlan& plan) {
    button_->setEnabled(true);
    map_->drawStations(stations, plan);
    stops_->setRowCount(int(plan.stops.size()));
    plan_ = plan;
    for (int row = 0; row < stops_->rowCount(); ++row) {
        const RouteStation& stop = plan.stops[row];
        const bool isBest = size_t(row) == plan.best;
        const QStringList cells{QString::number(stop.routeKm, 'f', 0),
                                (isBest ? "★ " : "") + stop.station.brand + " - " + stop.station.address,
                                QString::number(stop.price, 'f', 3),
                                QString::number(stop.offsetKm, 'f', 1) + " km"};
        for (int column = 0; column < cells.size(); ++column) {
            auto* item = new QTableWidgetItem(cells[column]);
            item->setToolTip(cells[column]);
            QFont font = item->font();
            font.setBold(isBest);
            item->setFont(font);
            stops_->setItem(row, column, item);
        }
    }
    if (plan.stops.empty()) {
        statusBar()->showMessage("No hay gasolineras con ese combustible junto a la ruta");
        return;
    }
    const RouteStation& best = plan.stops[plan.best];
    statusBar()->showMessage("Mejor opción: " + best.station.brand + " en el km "
        + QString::number(best.routeKm, 'f', 0) + ", a " + QString::number(best.price, 'f', 3) + " €/l");
}

void MainWindow::showError(const QString& message) {
    button_->setEnabled(true);
    statusBar()->showMessage(message);
}
