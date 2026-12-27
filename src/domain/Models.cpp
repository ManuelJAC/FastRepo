#include "domain/Models.h"
#include <QStringList>

// Lunes = 0 ... domingo = 6; -1 si no es válido
static int dayIndex(const QString& text) {
    const QString day = text.trimmed();
    return day.size() == 1 ? int(QStringLiteral("LMXJVSD").indexOf(day[0].toUpper())) : -1;
}

// "L-V", "S"...
static bool includesDay(const QString& days, int day) {
    const QStringList limits = days.split('-');
    const int first = dayIndex(limits.first()), last = dayIndex(limits.last());
    if (first < 0 || last < 0 || limits.size() > 2) return false;
    return first <= last ? day >= first && day <= last : day >= first || day <= last;
}

// "07:30" -> minutos desde medianoche; -1 si no es válido
static int toMinutes(const QString& text) {
    const QStringList parts = text.trimmed().split(':');
    if (parts.size() != 2) return -1;
    bool validHour = false, validMinute = false;
    const int hour = parts[0].toInt(&validHour), minute = parts[1].toInt(&validMinute);
    if (!validHour || !validMinute || hour < 0 || hour > 24 || minute < 0 || minute > 59) return -1;
    return hour * 60 + minute;
}

// Formato: "L-V: 07:00-14:00 y 16:00-22:00; S: 08:00-15:00; D: 24H"
bool GasStation::isOpen(const QDateTime& now) const {
    const int today = now.date().dayOfWeek() - 1;
    const int yesterday = (today + 6) % 7;
    const int minute = now.time().hour() * 60 + now.time().minute();

    for (const QString& section : horario.split(';', Qt::SkipEmptyParts)) {
        const qsizetype colon = section.indexOf(':');
        if (colon < 0) continue;
        const bool appliesToday = includesDay(section.left(colon), today);
        const bool appliesYesterday = includesDay(section.left(colon), yesterday);

        for (const QString& range : section.mid(colon + 1).split('y')) {
            if (range.trimmed().compare("24H", Qt::CaseInsensitive) == 0) {
                if (appliesToday) return true;
                continue;
            }
            const QStringList limits = range.split('-');
            if (limits.size() != 2) continue;
            const int start = toMinutes(limits[0]), end = toMinutes(limits[1]);
            if (start < 0 || end < 0) continue;
            if (start < end) {
                if (appliesToday && minute >= start && minute < end) return true;
            } else { // cruza la medianoche: 22:00-06:00
                if (appliesToday && minute >= start) return true;
                if (appliesYesterday && minute < end) return true;
            }
        }
    }
    return false;
}
