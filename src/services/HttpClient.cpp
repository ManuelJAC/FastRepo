#include "services/HttpClient.h"
#include <QNetworkReply>

void HttpClient::get(const QUrl& url, Ok<QByteArray> ok, Fail fail) {
    QNetworkRequest request(url);
    // Pon aquí tu contacto: Nominatim exige identificar la aplicación
    request.setHeader(QNetworkRequest::UserAgentHeader, "RutaRepostaje/0.1 (tu-correo@ejemplo.com)");
    request.setTransferTimeout(30000);
    QNetworkReply* reply = manager_.get(request);
    QObject::connect(reply, &QNetworkReply::finished, reply, [reply, ok, fail] {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) fail(reply->errorString());
        else ok(reply->readAll());
    });
}
