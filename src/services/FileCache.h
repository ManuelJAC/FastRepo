#pragma once
#include <QByteArray>
#include <QString>
#include <optional>

class FileCache {
public:
    std::optional<QByteArray> read(const QString& key, int maxAgeMinutes) const;
    void write(const QString& key, const QByteArray& data) const;
private:
    QString pathFor(const QString& key) const;
};
