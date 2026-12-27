#include "app/RoutePlannerController.h"
#include "domain/BestPerStretchStrategy.h"
#include "services/MineturStationRepository.h"
#include "services/NominatimGeocoder.h"
#include "services/OsrmRouteProvider.h"
#include "ui/MainWindow.h"
#include "ui/Theme.h"
#include <QApplication>
#include <QDebug>
#include <QSettings>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("RutaRepostaje");
    applyDarkTheme(app);

    const QSettings config(":/app.ini", QSettings::IniFormat);

    // Configuración personal, fuera del repositorio: ~/.config/RutaRepostaje/RutaRepostaje.conf
    const QSettings userConfig("RutaRepostaje", "RutaRepostaje");
    const QString email = userConfig.value("email").toString();
    if (email.isEmpty()) qWarning() << "Falta 'email' en" << userConfig.fileName();
    HttpClient http(email);
    FileCache cache;
    NominatimGeocoder geocoder(http, config.value("api/nominatim_url").toString());
    OsrmRouteProvider router(http, config.value("api/osrm_url").toString());
    MineturStationRepository repository(http, cache, config.value("api/fuel_url").toString(),
                                        config.value("route/cache_minutes", 30).toInt());
    const BestPerStretchStrategy strategy(config.value("route/stretch_km", 40).toDouble());
    RoutePlannerController controller(geocoder, router, repository, strategy,
                                      config.value("route/max_offset_km", 2.0).toDouble());

    MainWindow window(controller);
    window.show();
    return app.exec();
}
