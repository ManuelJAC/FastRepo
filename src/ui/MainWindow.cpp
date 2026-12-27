#include "ui/MainWindow.h"
#include "ui/MapView.h"
#include <QAbstractItemView>
#include <QButtonGroup>
#include <QFormLayout>
#include <QFrame>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QStatusBar>
#include <QTableWidget>
#include <QVBoxLayout>

// Panel redondeado; el estilo está en resources/dark.qss
static QFrame* makeCard() {
    auto* card = new QFrame;
    card->setObjectName("card");
    return card;
}

MainWindow::MainWindow(RoutePlannerController& controller) : controller_(controller) {
    auto* central = new QWidget;
    auto* layout = new QHBoxLayout(central);
    layout->setContentsMargins(16, 16, 16, 8);
    layout->setSpacing(16);

    auto* formCard = makeCard();
    auto* form = new QFormLayout(formCard);
    form->setContentsMargins(18, 16, 18, 18);
    form->setVerticalSpacing(8);
    form->setRowWrapPolicy(QFormLayout::WrapAllRows); // etiqueta encima del campo
    form->addRow("Origen", origin_ = new QLineEdit);
    origin_->setPlaceholderText("Ej.: Cádiz");
    form->addRow("Destino", destination_ = new QLineEdit);
    destination_->setPlaceholderText("Ej.: Madrid");
    // Botones en vez de desplegable: las ventanas emergentes fallan en Wayland con WSL
    auto* fuelBar = new QFrame;
    fuelBar->setObjectName("segmented");
    auto* fuelLayout = new QHBoxLayout(fuelBar);
    fuelLayout->setContentsMargins(3, 3, 3, 3);
    fuelLayout->setSpacing(3);
    fuel_ = new QButtonGroup(this); // exclusivo: siempre hay uno marcado
    const auto addFuel = [&](const QString& text, FuelType type) {
        auto* option = new QPushButton(text);
        option->setCheckable(true);
        option->setCursor(Qt::PointingHandCursor);
        fuel_->addButton(option, int(type));
        fuelLayout->addWidget(option, 1);
    };
    addFuel("Gasóleo A", FuelType::DieselA);
    addFuel("Gasolina 95", FuelType::Gasoline95);
    addFuel("Gasolina 98", FuelType::Gasoline98);
    fuel_->button(int(FuelType::DieselA))->setChecked(true);
    form->addRow("Combustible", fuelBar);
    form->addRow(button_ = new QPushButton("Calcular ruta"));
    button_->setCursor(Qt::PointingHandCursor);

    stops_ = new QTableWidget(0, 4);
    stops_->setHorizontalHeaderLabels({"Km", "Gasolinera", "€/l", "Desvío"});
    stops_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    stops_->setSelectionBehavior(QAbstractItemView::SelectRows);
    stops_->setSelectionMode(QAbstractItemView::SingleSelection);
    stops_->setShowGrid(false);
    stops_->verticalHeader()->hide();
    stops_->verticalHeader()->setDefaultSectionSize(42);
    stops_->horizontalHeader()->setHighlightSections(false);
    stops_->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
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
    sideLayout->setContentsMargins(0, 0, 0, 0);
    sideLayout->setSpacing(16);
    auto* stopsCard = makeCard();
    auto* stopsLayout = new QVBoxLayout(stopsCard);
    stopsLayout->setContentsMargins(10, 8, 10, 10);
    stopsLayout->addWidget(stops_);
    sideLayout->addWidget(formCard);
    sideLayout->addWidget(stopsCard, 1);
    layout->addWidget(side);
    layout->addWidget(map_ = new MapView, 1);
    setCentralWidget(central);
    statusBar()->setSizeGripEnabled(false);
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
    controller_.planTrip(origin, destination, static_cast<FuelType>(fuel_->checkedId()));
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
