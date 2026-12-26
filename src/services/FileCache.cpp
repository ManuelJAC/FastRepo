#include "services/FileCache.h"
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>

QString FileCache::pathFor(const QString& key) const {
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
    QDir().mkpath(dir);
    return dir + "/" + key;
}

std::optional<QByteArray> FileCache::read(const QString& key, int maxAgeMinutes) const {
    const QString path = pathFor(key);
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) return std::nullopt;
    if (QFileInfo(path).lastModified().secsTo(QDateTime::currentDateTime()) > maxAgeMinutes * 60)
        return std::nullopt;
    return file.readAll();
}

void FileCache::write(const QString& key, const QByteArray& data) const {
    QFile file(pathFor(key));
    if (file.open(QIODevice::WriteOnly)) file.write(data);
}
