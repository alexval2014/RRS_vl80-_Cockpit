// R4: проверка настоящим QDataStream и действующим C++ parseFeedback.
// Требует Qt6::Core. В контрольной точке без Qt этот тест имеет статус NOT RUN.
#include "feedback.h"
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QtGlobal>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
int checks = 0;
void check(bool condition, const char *message)
{
    ++checks;
    if (!condition) throw std::runtime_error(message);
}

QByteArray frame(quint8 type, const QByteArray &payload)
{
    QByteArray bytes;
    QDataStream stream(&bytes, QIODevice::WriteOnly);
    // Точность/порядок/версию намеренно не задаём: проверяем default Qt как в RRS.
    stream << quint32(10 + payload.size()) << type << false << payload;
    check(stream.status() == QDataStream::Ok, "Qt frame serialization failed");
    return bytes;
}

QByteArray feedback(qint32 vehicle, const QVector<float> &values)
{
    QByteArray bytes;
    QDataStream stream(&bytes, QIODevice::WriteOnly);
    stream << vehicle << quint32(values.size());
    for (float value : values) stream << value;
    check(stream.status() == QDataStream::Ok, "Qt feedback serialization failed");
    return bytes;
}

void reject(const QByteArray &bytes)
{
    QVector<float> output{99.0f};
    check(!parseFeedback(bytes, 7, output), "malformed feedback was accepted");
    check(output == QVector<float>{99.0f}, "failed parser changed caller output");
}

void goldenTests(const QString &path)
{
    QFile file(path);
    check(file.open(QIODevice::ReadOnly), "cannot read golden_vectors.json");
    QJsonParseError error;
    const auto document = QJsonDocument::fromJson(file.readAll(), &error);
    check(error.error == QJsonParseError::NoError && document.isObject(), "bad golden JSON");
    const auto vectors = document.object().value("vectors").toArray();
    check(vectors.size() == 8, "expected eight golden vectors");
    for (const auto &item : vectors) {
        const auto vector = item.toObject();
        const auto operation = vector.value("operation").toString();
        const auto args = vector.value("args").toArray();
        const auto expected = QByteArray::fromHex(vector.value("hex").toString().toLatin1());
        QByteArray payload;
        QDataStream out(&payload, QIODevice::WriteOnly);
        quint8 type = 0;
        if (operation == "control") {
            type = 30;
            // Сначала C++ float, затем default DoublePrecision — ключевой случай 0.1.
            float value = static_cast<float>(args.at(3).toDouble());
            // JSON-парсер вправе нормализовать -0.0 в 0; тестовый сценарий
            // задаёт знак явно до передачи числа настоящему QDataStream.
            if (vector.value("name").toString() == "control_negative_zero")
                value = -0.0f;
            out << qint32(args.at(0).toInt()) << qint32(args.at(1).toInt())
                << quint16(args.at(2).toInt()) << value << qint8(args.at(4).toInt());
            QDataStream in(expected.mid(10));
            qint32 vehicle = -1, cab = -1;
            quint16 id = 0;
            float decoded = 0.0f;
            qint8 priority = -1;
            in >> vehicle >> cab >> id >> decoded >> priority;
            check(in.status() == QDataStream::Ok && in.atEnd(), "Qt could not read golden command");
            check(vehicle == args.at(0).toInt() && cab == args.at(1).toInt()
                  && id == args.at(2).toInt() && decoded == value
                  && priority == args.at(4).toInt(), "Qt command field mismatch");
        } else if (operation == "get") {
            type = 40;
            out << qint32(args.at(0).toInt()) << qint8(args.at(1).toBool() ? 1 : 0);
        } else if (operation == "priority") {
            type = 42;
            out << qint32(args.at(0).toInt()) << qint8(args.at(1).toInt());
        } else if (operation == "feedback") {
            type = 41;
            QVector<float> values;
            for (const auto &value : vector.value("values").toArray())
                values.push_back(static_cast<float>(value.toDouble()));
            payload = feedback(vector.value("vehicle").toInt(), values);
            QVector<float> parsed;
            check(parseFeedback(expected.mid(10), vector.value("vehicle").toInt(), parsed),
                  "production C++ parser rejected golden feedback");
            check(parsed == values, "production C++ parser returned wrong values");
        } else {
            throw std::runtime_error("unknown golden operation");
        }
        check(out.status() == QDataStream::Ok, "Qt payload serialization failed");
        const auto actual = frame(type, payload);
        check(actual.size() == vector.value("size").toInt(), "golden packet size mismatch");
        check(actual == expected, "actual Qt producer differs from reference bytes");
    }
}

void malformedTests()
{
    const auto good = feedback(7, QVector<float>{1.0f, 2.0f, 3.5f});
    for (qsizetype size = 0; size < good.size(); ++size) reject(good.left(size));
    reject(good + char(0));
    reject(feedback(8, QVector<float>{1.0f}));
    reject(feedback(7, {}));
    reject(feedback(7, QVector<float>{std::numeric_limits<float>::quiet_NaN()}));
    reject(feedback(7, QVector<float>{std::numeric_limits<float>::infinity()}));
    reject(feedback(7, QVector<float>{-std::numeric_limits<float>::infinity()}));
    QByteArray tooMany;
    QDataStream countStream(&tooMany, QIODevice::WriteOnly);
    countStream << qint32(7) << quint32(65537);
    reject(tooMany);
    QByteArray legacy;
    QDataStream legacyStream(&legacy, QIODevice::WriteOnly);
    legacyStream.setFloatingPointPrecision(QDataStream::SinglePrecision);
    legacyStream << qint32(7) << quint32(3) << 1.0f << 2.0f << 3.5f;
    reject(legacy);
    QByteArray overflow;
    QDataStream overflowStream(&overflow, QIODevice::WriteOnly);
    overflowStream << qint32(7) << quint32(1) << 1e300;
    reject(overflow);
    QVector<float> output;
    check(parseFeedback(feedback(7, QVector<float>(65536, 0.0f)), 7, output)
          && output.size() == 65536, "maximum feedback count must be accepted");
}
} // namespace

int main(int argc, char **argv)
{
    try {
        check(argc == 2, "usage: vl80_qt_wire_behavior golden_vectors.json");
        goldenTests(QString::fromLocal8Bit(argv[1]));
        malformedTests();
        std::cout << "PASS: Qt " << qVersion() << ", " << checks << " checks\n";
        std::cout << "LIMIT: Qt producer and C++ parser checked; live RRS/WT32 NOT tested\n";
        return 0;
    } catch (const std::exception &error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}
