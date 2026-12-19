#pragma once
#include <QDataStream>
#include <QIODevice>
#include <QVector>
#include <cmath>
#include <cstdint>
// Pinned RRS/Qt default DoublePrecision: each streamed float occupies 8 bytes.
inline bool parseFeedback(const QByteArray &data, int expected, QVector<float> &result)
{
    if (data.size() < 8) return false;
    QDataStream stream(data);
    std::int32_t vehicle = -1; std::uint32_t count = 0;
    stream >> vehicle >> count;
    if (vehicle != expected || count == 0 || count > 65536 || data.size() != 8 + 8 * qint64(count)) return false;
    QVector<float> values(int(count), 0.0f);
    for (float &value : values) { stream >> value; if (!std::isfinite(value)) return false; }
    if (stream.status() != QDataStream::Ok) return false;
    result = values;
    return true;
}
