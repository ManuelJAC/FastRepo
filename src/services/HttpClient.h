#pragma once
#include "services/Interfaces.h"
#include <QNetworkAccessManager>
#include <QUrl>

class HttpClient {
public:
    void get(const QUrl& url, Ok<QByteArray> ok, Fail fail);
private:
    QNetworkAccessManager manager_;
};
