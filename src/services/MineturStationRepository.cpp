#include "services/MineturStationRepository.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

static const QString cacheKey = "stations.json";

void MineturStationRepository::stations(Ok<std::vector<GasStation>> ok, Fail fail) {
    if (const auto cached = cache_.read(cacheKey, cacheMinutes_)) {
        auto list = parse(*cached);
        if (!list.empty()) {
            ok(std::move(list));
            return;
        }
    }
    http_.get(QUrl(url_), [this, ok, fail](const QByteArray& data) {
        auto list = parse(data);
        if (list.empty()) {
            fail("El servicio de precios no ha devuelto gasolineras");
            return;
        }
        cache_.write(cacheKey, data);
        ok(std::move(list));
    }, [fail](const QString& error) { fail("No se han podido descargar los precios: " + error); });
}

std::vector<GasStation> MineturStationRepository::parse(const QByteArray& json) {
    std::vector<GasStation> result;
    const QJsonArray list = QJsonDocument::fromJson(json).object()["ListaEESSPrecio"].toArray();
    result.reserve(list.size());
    for (const auto& value : list) {
        const QJsonObject o = value.toObject();
        if (o[u"Tipo Venta"].toString() != "P") continue; // solo venta al público
        const auto lat = parseDecimal(o[u"Latitud"].toString());
        const auto lon = parseDecimal(o[u"Longitud (WGS84)"].toString());
        if (!lat || !lon) continue;
        GasStation s;
        s.id = o[u"IDEESS"].toString();
        s.horario = o[u"Horario"].toString();
        parseDate(s);
        s.brand = o[u"Rótulo"].toString();
        s.address = o[u"Dirección"].toString();
        const QString town = o[u"Municipio"].toString();
        if (!town.isEmpty()) s.address += ", " + town;
        s.position = {*lat, *lon};
        s.dieselA = parseDecimal(o[u"Precio Gasoleo A"].toString());
        s.gasoline95 = parseDecimal(o[u"Precio Gasolina 95 E5"].toString());
        s.gasoline98 = parseDecimal(o[u"Precio Gasolina 98 E5"].toString());
        result.push_back(std::move(s));
    }
    return result;
}

std::optional<double> MineturStationRepository::parseDecimal(const QString& text) {
    bool valid = false;
    const double value = QString(text).replace(',', '.').toDouble(&valid);
    if (!valid) return std::nullopt;
    return value;
}

void MineturStationRepository::parseDate(GasStation& station) {
    if (station.horario.isEmpty()) return;
    else{
        //"L-D: 07:00-22:00"
        qsizetype pos = station.horario.indexOf(":");
        if (pos == -1) return;
        else {
            station.day = station.horario.left(pos);
            station.time = station.horario.mid(pos + 1).trimmed();
        }
        
    }
}

