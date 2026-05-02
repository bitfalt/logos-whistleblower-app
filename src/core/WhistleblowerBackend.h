#pragma once
#include <QJsonArray>
#include <QJsonObject>
#include <QSet>
#include <QString>
#include <QHash>
struct UploadRequest{QString id;QString filePath;QJsonObject metadata;qint64 sizeBytes=0;QString contentType;QString title;QString description;QJsonArray tags;};
class WhistleblowerBackend{public:WhistleblowerBackend();void setPersistencePath(const QString&);QString persistencePath()const;QJsonObject initialize(const QJsonObject&);QJsonObject status()const;QJsonObject prepareUpload(const QString&,const QJsonObject&);QJsonObject completeUpload(const QString&,const QString&);QJsonObject validateEnvelope(const QJsonObject&)const;QJsonObject recordReceived(const QString&,const QString&,const QByteArray&,const QString&);QJsonArray drainReceived();QJsonObject queueAnchors(const QJsonArray&);QJsonObject queryRegistry(const QString&)const;QString topic()const;static QString compact(const QJsonObject&);static QString errorString(const QString&);static QString sha256Hex(const QByteArray&);static QJsonObject parseObject(const QString&,QString* error=nullptr);private:QString ensurePersistencePath();void loadSeen();void saveSeen()const;void appendAnchorQueue(const QJsonObject&);QJsonObject buildEnvelope(const UploadRequest&,const QString&)const;QString m_topic;QString m_registryProgram;QString m_persistencePath;bool m_initialized=false;QHash<QString,UploadRequest> m_pending;QSet<QString> m_seen;QJsonArray m_received;};
