#include "services/HttpClient.h"
#include <QNetworkReply>

// Nominatim exige identificar la aplicación con un contacto
HttpClient::HttpClient(const QString& contactEmail)
    : userAgent_(QString("RutaRepostaje/0.1 (%1)").arg(contactEmail)) {}

void HttpClient::get(const QUrl& url, Ok<QByteArray> ok, Fail fail) {
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, userAgent_);
    request.setTransferTimeout(30000);
    QNetworkReply* reply = manager_.get(request);
    QObject::connect(reply, &QNetworkReply::finished, reply, [reply, ok, fail] {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) fail(reply->errorString());
        else ok(reply->readAll());
    });
}
