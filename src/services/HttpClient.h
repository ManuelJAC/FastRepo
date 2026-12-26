#pragma once
#include "services/Interfaces.h"
#include <QNetworkAccessManager>
#include <QString>
#include <QUrl>

class HttpClient {
public:
    explicit HttpClient(const QString& contactEmail);
    void get(const QUrl& url, Ok<QByteArray> ok, Fail fail);
private:
    QNetworkAccessManager manager_;
    QString userAgent_;
};
