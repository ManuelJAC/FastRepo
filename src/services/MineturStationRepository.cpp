#include "services/MineturStationRepository.h"

void MineturStationRepository::stations(Ok<std::vector<GasStation>>, Fail fail) {
    // TODO(fase1): leer de cache_, si caducó descargar con http_ y guardar
    fail("Descarga de precios pendiente de implementar");
}

std::vector<GasStation> MineturStationRepository::parse(const QByteArray&) {
    // TODO(fase1): recorrer "ListaEESSPrecio" y quedarse con "Tipo Venta" == "P"
    return {};
}

std::optional<double> MineturStationRepository::parseDecimal(const QString&) {
    // TODO(fase1): "1,459" -> 1.459; texto vacío -> nullopt
    return std::nullopt;
}
