#include <QCoreApplication>
#include <QCommandLineParser>
#include <QDataStream>
#include <QElapsedTimer>
#include <QTimer>
#include <QTextStream>
#include <tcp-client.h>
#include <control-priority.h>
#include "feedback.h"
#include <csignal>
#include <limits>
#include <stdexcept>

static volatile std::sig_atomic_t stop_requested = 0;
static void stopHandler(int) { stop_requested = 1; }
static int integer(const QString &s, int lo, int hi)
{
    bool ok = false; const int v = s.toInt(&ok);
    if (!ok || v < lo || v > hi) throw std::runtime_error("Invalid integer/range");
    return v;
}
int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    QCoreApplication::setApplicationName("rrs-vl80-tcp-probe");
    QCommandLineParser parser; parser.addHelpOption();
    parser.addOptions({{{"H", "host"}, "RRS host", "host", "127.0.0.1"},
        {{"p", "port"}, "TCP port", "port", "1992"},
        {{"v", "vehicle"}, "Required current-session vehicle index (Viewer F9)", "index"},
        {{"c", "cab"}, "Only cab 0 is supported by VL80", "index", "0"},
        {{"i", "interval"}, "Polling interval >=100 ms", "ms", "100"},
        {{"s", "signals"}, "Feedback IDs", "ids", "401,410,411,413,421,422,423"},
        {{"S", "set"}, "Single ID=value HARDWARE command; repeat option for more", "id=value"},
        {"duration-ms", "Clean exit after ms, 0 waits for SIGINT/SIGTERM", "ms", "0"}});
    parser.process(app);
    try {
        if (!parser.isSet("vehicle")) throw std::runtime_error("--vehicle must be selected for current session");
        const int vehicle = integer(parser.value("vehicle"), 0, std::numeric_limits<int>::max());
        const int cab = integer(parser.value("cab"), 0, 0);
        const int port = integer(parser.value("port"), 1, 65535);
        const int interval = integer(parser.value("interval"), 100, 60000);
        const int duration = integer(parser.value("duration-ms"), 0, std::numeric_limits<int>::max());
        if (parser.value("host").trimmed().isEmpty()) throw std::runtime_error("Host is empty");
        QList<int> wanted;
        for (const auto &s : parser.value("signals").split(',')) wanted.push_back(integer(s, 0, 65535));
        QList<QPair<int, float>> commands;
        for (const auto &s : parser.values("set")) {
            const auto parts = s.split('=');
            if (parts.size() != 2) throw std::runtime_error("Expected --set ID=value");
            bool ok = false; const float value = parts[1].toFloat(&ok);
            if (!ok || !std::isfinite(value)) throw std::runtime_error("Command value must be finite");
            commands.append({integer(parts[0], 0, 65535), value});
        }
        TcpClient client;
        QTimer poll, watch; poll.setInterval(interval); watch.setInterval(50);
        QElapsedTimer age, rtt;
        bool pending=false, connected_once=false, closing=false, touched=false, stale=false, lost=false;
        int exit_code=0;
        auto shutdown = [&]() {
            if (closing) return; closing=true; poll.stop(); watch.stop();
            if (touched && client.isConnected()) {
                client.sendSetVehicleControlPriority(vehicle, static_cast<std::int8_t>(CTRL_PRIORITY_FULL));
                QTextStream(stdout) << "CLEAN RELEASE FULL sent; protocol has no ACK" << Qt::endl;
            } else if (touched) QTextStream(stdout) << "Priority release unavailable: disconnected" << Qt::endl;
            QTimer::singleShot(200, &app, [&]() { app.exit(exit_code); });
        };
        auto request = [&]() {
            if (closing || pending || !client.isConnected()) return;
            pending=true; rtt.restart(); client.sendRequestVehicleSignals(vehicle, false);
        };
        QObject::connect(&poll, &QTimer::timeout, request);
        QObject::connect(&client, &TcpClient::connected, [&]() {
            if (connected_once || closing) { exit_code=3; shutdown(); return; }
            connected_once=true; age.start();
            QTextStream(stdout) << "CONNECTED vehicle=" << vehicle << " cab=" << cab << Qt::endl;
            for (const auto &command : commands) {
                QByteArray payload; QDataStream stream(&payload, QIODevice::WriteOnly);
                stream << std::int32_t(vehicle) << std::int32_t(cab) << std::uint16_t(command.first)
                       << command.second << std::int8_t(CTRL_PRIORITY_HARDWARE);
                client.slotSendVehicleControlCommand(payload); touched=true;
            }
            request(); poll.start();
        });
        QObject::connect(&client, &TcpClient::disconnected, [&]() {
            if (connected_once && !closing) {
                QTextStream(stdout) << "DISCONNECTED: reselect vehicle index; commands will not replay" << Qt::endl;
                exit_code=3; shutdown();
            }
        });
        QObject::connect(&client, &TcpClient::sigVehicleSignalsReceived, [&](QByteArray &data) {
            QVector<float> values;
            if (!parseFeedback(data, vehicle, values)) {
                QTextStream(stdout) << "Rejected malformed/wrong-vehicle feedback" << Qt::endl; return;
            }
            pending=false; age.restart(); stale=false; lost=false;
            QTextStream out(stdout); out << "RX vehicle=" << vehicle << " count=" << values.size() << " rtt=" << rtt.elapsed() << "ms";
            for (int id : wanted) if (id < values.size()) out << " [" << id << "]=" << values[id];
            out << Qt::endl;
        });
        QObject::connect(&watch, &QTimer::timeout, [&]() {
            if (stop_requested) { shutdown(); return; }
            if (!age.isValid()) return;
            if (age.elapsed() >= 500 && !stale) { stale=true; QTextStream(stdout) << "FEEDBACK STALE" << Qt::endl; }
            if (age.elapsed() >= 2000 && !lost) { lost=true; QTextStream(stdout) << "FEEDBACK LOST" << Qt::endl; }
            if (pending && rtt.elapsed() >= 2000) { pending=false; request(); }
        });
        QObject::connect(&client, &TcpClient::sendLogMessage, [](const QString &s) { QTextStream(stdout) << s << Qt::endl; });
        std::signal(SIGINT, stopHandler); std::signal(SIGTERM, stopHandler);
        if (duration) QTimer::singleShot(duration, &app, shutdown);
        tcp_config_t cfg; cfg.host_addr=parser.value("host"); cfg.port=quint16(port); cfg.reconnect_interval=500; cfg.show_server_addr=true;
        watch.start(); client.init(cfg); return app.exec();
    } catch (const std::exception &e) { QTextStream(stderr) << e.what() << Qt::endl; return 2; }
}
