#pragma once
#include "services/HttpClient.h"
#include "services/FileCache.h"
class MineturStationRepository : public IStationRepository {
public:
    MineturStationRepository(HttpClient& http, FileCache& cache, const QString& url, int cacheMinutes)
        : http_(http), cache_(cache), url_(url), cacheMinutes_(cacheMinutes) {}
    static std::vector<GasStation> parse(const QByteArray& json);
    static std::optional<double> parseDecimal(const QString& text);
    static void parseDate(GasStation& station);
    void stations(Ok<std::vector<GasStation>> ok, Fail fail) override;
private:
    HttpClient& http_;
    FileCache& cache_;
    QString url_;
    int cacheMinutes_;
};
