#include <QtTest/QtTest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>
#include "WhistleblowerPlugin.h"

class WhistleblowerPluginTest: public QObject{Q_OBJECT private slots:void identity();void initializeReturnsStatus();void rejectsMissingFile();void dedupesDeliveryEnvelope();};
static QJsonObject parse(const QString&s){QJsonParseError e;auto d=QJsonDocument::fromJson(s.toUtf8(),&e);QCOMPARE(e.error,QJsonParseError::NoError);QVERIFY(d.isObject());return d.object();}
void WhistleblowerPluginTest::identity(){WhistleblowerPlugin p;QCOMPARE(p.name(),QString("whistleblower"));QCOMPARE(p.version(),QString("0.1.0"));}
void WhistleblowerPluginTest::initializeReturnsStatus(){QTemporaryDir dir;WhistleblowerPlugin p;p.setProperty("instancePersistencePath",dir.path());p.initLogos(nullptr);auto r=parse(p.initialize("{}"));QCOMPARE(r["ok"].toBool(),true);auto s=parse(p.getStatus());QCOMPARE(s["status"].toString(),QString("ready"));}
void WhistleblowerPluginTest::rejectsMissingFile(){WhistleblowerPlugin p;p.initLogos(nullptr);p.initialize("{}");auto r=parse(p.uploadAndBroadcast("/no/such/file.pdf","{\"title\":\"x\",\"description\":\"y\",\"content_type\":\"application/pdf\"}"));QVERIFY(r.contains("error"));}
void WhistleblowerPluginTest::dedupesDeliveryEnvelope(){QTemporaryDir dir;WhistleblowerPlugin p;p.setProperty("instancePersistencePath",dir.path());p.initLogos(nullptr);p.initialize("{}");QByteArray payload=R"({"cid":"bafy-demo","title":"t","description":"d","content_type":"text/plain","size_bytes":4,"timestamp":"2026-05-02T00:00:00Z","tags":[],"id":"same"})";auto one=parse(p.recordDeliveryMessage("hash1","/whistleblower/1/documents/json",QString::fromLatin1(payload.toBase64()),"1"));QCOMPARE(one["accepted"].toBool(),true);auto two=parse(p.recordDeliveryMessage("hash2","/whistleblower/1/documents/json",QString::fromLatin1(payload.toBase64()),"2"));QCOMPARE(two["duplicate"].toBool(),true);auto d=parse(p.drainReceived());QCOMPARE(d["envelopes"].toArray().size(),1);}
QTEST_MAIN(WhistleblowerPluginTest)
#include "test_whistleblower_plugin.moc"
