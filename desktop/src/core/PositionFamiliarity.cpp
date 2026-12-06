#include "PositionFamiliarity.h"

#include <QHash>

#include <algorithm>
#include <cmath>

namespace fm::PositionFamiliarity {

const QStringList &positions()
{
    static const QStringList list = {
        QStringLiteral("GK"),     QStringLiteral("D (L)"),  QStringLiteral("D (C)"),
        QStringLiteral("D (R)"),  QStringLiteral("WB (L)"), QStringLiteral("WB (R)"),
        QStringLiteral("DM"),     QStringLiteral("M (L)"),  QStringLiteral("M (C)"),
        QStringLiteral("M (R)"),  QStringLiteral("AM (L)"), QStringLiteral("AM (C)"),
        QStringLiteral("AM (R)"), QStringLiteral("ST (C)"),
    };
    return list;
}

int indexOf(const QString &position)
{
    static const QHash<QString, int> index = [] {
        QHash<QString, int> h;
        for (int i = 0; i < positions().size(); ++i)
            h.insert(positions().at(i), i);
        return h;
    }();
    return index.value(position, -1);
}

bool known(const Ratings &ratings)
{
    return std::any_of(ratings.cbegin(), ratings.cend(), [](uint8_t v) { return v != 0; });
}

QString pack(const Ratings &ratings)
{
    if (!known(ratings))
        return {};
    QStringList parts;
    for (const uint8_t value : ratings)
        parts << QString::number(value);
    return parts.join(QLatin1Char(','));
}

Ratings unpack(const QString &text)
{
    Ratings result{};
    const QStringList parts = text.split(QLatin1Char(','));
    if (parts.size() != kCount)
        return result;
    Ratings parsed{};
    for (int i = 0; i < kCount; ++i) {
        bool ok = false;
        const int value = parts.at(i).trimmed().toInt(&ok);
        if (!ok || value < 1 || value > 20)
            return result;
        parsed[size_t(i)] = uint8_t(value);
    }
    return parsed;
}

int best(const Ratings &ratings, const QStringList &list)
{
    int value = 0;
    for (const QString &position : list) {
        const int i = indexOf(position);
        if (i >= 0)
            value = std::max(value, int(ratings[size_t(i)]));
    }
    return value;
}

double Curve::factor(int rating) const
{
    if (rating <= 0 || rating < lowest)
        return 0.0;
    if (rating >= full || full <= lowest)
        return 1.0;
    const double t = double(rating - lowest) / double(full - lowest);
    const double low = std::clamp(lowestFactor, 0.0, 1.0);
    const double s = std::max(shape, 0.1);
    return low + (1.0 - low) * (1.0 - std::pow(1.0 - t, s));
}

} // namespace fm::PositionFamiliarity
