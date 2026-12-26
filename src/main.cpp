#include "app/RoutePlannerController.h"
#include "domain/GreedyRefuelStrategy.h"
#include "services/MineturStationRepository.h"
#include "services/NominatimGeocoder.h"
#include "services/OsrmRouteProvider.h"
#include "ui/MainWindow.h"
#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("RutaRepostaje");

    // TODO(fase1): leer las URLs de :/app.ini con QSettings
    HttpClient http;
    FileCache cache;
    NominatimGeocoder geocoder(http);
    OsrmRouteProvider router(http);
    MineturStationRepository repository(http, cache);
    GreedyRefuelStrategy strategy;
    RoutePlannerController controller(geocoder, router, repository, strategy);

    MainWindow window(controller);
    window.show();
    return app.exec();
}
