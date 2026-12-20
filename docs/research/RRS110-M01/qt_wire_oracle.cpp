// Research-only producer for pinned RRS; not production/client code.
// Run with TSV from this directory. Negative fixtures belong to client parser tests.
#include <QCoreApplication>
#include <QDataStream>
#include <QFile>
#include <QIODevice>
#include <QTextStream>
#include <QMap>
#include <cstdint>
#include <network-data-types.h>
#include <cmath>

static QByteArray envelope(StructureType type, const QByteArray &payload)
{
    network_data_t data;
    data.stype=type; data.data=payload;
    return data.serialize(false);
}
static QByteArray control(int cab, quint16 id, float value, bool param, qint8 priority)
{
    QByteArray a; QDataStream s(&a,QIODevice::WriteOnly);
    s << qint32(7) << qint32(cab) << id << value << quint32(param?1:0);
    if(param) s << float(-2.5);
    s << priority;
    return envelope(STYPE_SEND_VEHICLE_CONTROL_COMMAND,a);
}
static QByteArray init()
{
    QByteArray a; QDataStream s(&a,QIODevice::WriteOnly);
    s << qint32(7) << qint32(1) << qint32(141) << float(1);
    return envelope(STYPE_VEHICLE_CONTROL_INPUT_INIT,a);
}
static QByteArray request(StructureType type, qint8 arg)
{
    QByteArray a; QDataStream s(&a,QIODevice::WriteOnly);
    s << qint32(7) << arg;
    return envelope(type,a);
}
static QByteArray feedback()
{
    QByteArray a; QDataStream s(&a,QIODevice::WriteOnly);
    s << qint32(7) << quint32(3) << float(1) << float(2) << float(3.5);
    return envelope(STYPE_VEHICLE_SIGNALS,a);
}
int main(int argc,char** argv)
{
    QCoreApplication app(argc,argv);
    static_assert(STYPE_SEND_VEHICLE_CONTROL_COMMAND==30);
    static_assert(STYPE_VEHICLE_CONTROL_INPUT_INIT==39);
    static_assert(STYPE_GET_VEHICLE_SIGNALS==40);
    static_assert(STYPE_VEHICLE_SIGNALS==41);
    static_assert(STYPE_SET_VEHICLE_CONTROL_PRIORITY==42);
    if(argc!=2) return 2;
    QFile file(QString::fromLocal8Bit(argv[1]));
    if(!file.open(QIODevice::ReadOnly)) return 2;
    QMap<QByteArray,QByteArray> actual{
        {"control_n0",control(0,129,3,false,1)},
        {"control_n1",control(1,149,0.1f,true,1)},
        {"control_negative_zero",control(0,131,-0.0f,false,2)},
        {"init",init()},
        {"get_no_compression",request(STYPE_GET_VEHICLE_SIGNALS,1)},
        {"get_allow_compression",request(STYPE_GET_VEHICLE_SIGNALS,0)},
        {"feedback_three",feedback()},
        {"priority_full",request(STYPE_SET_VEHICLE_CONTROL_PRIORITY,2)}
    };
    file.readLine(); int checks=0;
    while(!file.atEnd()) {
        auto cols=file.readLine().trimmed().split('\t');
        if(cols.size()!=6) return 3;
        if(cols[4]!="ACCEPT") continue;
        if(!actual.contains(cols[0])) return 4;
        auto bytes=actual.take(cols[0]);
        if(bytes.size()!=cols[2].toInt() || bytes.toHex()!=cols[3]) {
            QTextStream(stderr) << "Mismatch " << cols[0] << Qt::endl; return 5;
        }
        network_data_t decoded; decoded.deserialize(bytes);
        if(int(decoded.stype)!=cols[1].toInt() ||
           decoded.data!=bytes.mid(10)) return 6;
        ++checks;
    }
    if(!actual.empty() || checks!=8) return 7;
    // Verify actual raw-LZ4 envelope and roundtrip on compressible data.
    network_data_t packed; packed.stype=STYPE_VEHICLE_SIGNALS;
    packed.data=QByteArray(11208,'\0'); auto compressed=packed.serialize(true);
    if(compressed.size()<14 || compressed[5]!=1) return 8;
    network_data_t unpacked; unpacked.deserialize(compressed);
    if(unpacked.stype!=STYPE_VEHICLE_SIGNALS || unpacked.data!=packed.data) return 9;
    QTextStream(stdout) << "Qt oracle 8 vectors + LZ4 roundtrip PASS" << Qt::endl;
    return 0;
}
