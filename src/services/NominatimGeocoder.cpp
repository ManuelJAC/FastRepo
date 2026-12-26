#include "services/NominatimGeocoder.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUrlQuery>

void NominatimGeocoder::geocode(const QString& place, Ok<GeoPoint> ok, Fail fail) {
    QUrlQuery query;
    query.addQueryItem("format", "json");
    query.addQueryItem("limit", "1");
    query.addQueryItem("countrycodes", "es"); // los precios solo cubren España
    query.addQueryItem("q", QString::fromUtf8(QUrl::toPercentEncoding(place)));
    QUrl url(baseUrl_);
    url.setQuery(query);
    http_.get(url, [place, ok, fail](const QByteArray& data) {
        const QJsonArray results = QJsonDocument::fromJson(data).array();
        if (results.isEmpty()) {
            fail("No se ha encontrado «" + place + "»");
            return;
        }
        const QJsonObject first = results.first().toObject();
        ok({first["lat"].toString().toDouble(), first["lon"].toString().toDouble()});
    }, fail);
}
