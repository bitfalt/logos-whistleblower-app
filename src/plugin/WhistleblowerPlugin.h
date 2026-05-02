#pragma once
#include <QObject>
#include <QScopedPointer>
#include <QString>
#include <QVariantList>
#include "interface.h"
#include "WhistleblowerBackend.h"
class StorageModule; class DeliveryModule;
class WhistleblowerPlugin: public QObject, public PluginInterface{Q_OBJECT Q_PLUGIN_METADATA(IID "org.logos.WhistleblowerInterface" FILE "plugin_metadata.json") Q_INTERFACES(PluginInterface)
public: explicit WhistleblowerPlugin(QObject* parent=nullptr); ~WhistleblowerPlugin() override; QString name()const override{return "whistleblower";} QString version()const override{return "0.1.0";} Q_INVOKABLE void initLogos(LogosAPI* api); Q_INVOKABLE QString initialize(const QString& configJson="{}"); Q_INVOKABLE QString getStatus()const; Q_INVOKABLE QString uploadAndBroadcast(const QString& filePath,const QString& metadataJson); Q_INVOKABLE QString broadcastEnvelope(const QString& envelopeJson); Q_INVOKABLE QString subscribe(const QString& topic); Q_INVOKABLE QString drainReceived(); Q_INVOKABLE QString recordDeliveryMessage(const QString& messageHash,const QString& topic,const QString& base64Payload,const QString& timestampNs); Q_INVOKABLE QString recordStorageUploadDone(const QVariantList& data); Q_INVOKABLE QString anchorBatch(const QString& envelopesJson); Q_INVOKABLE QString queryRegistry(const QString& cid)const;
signals: void eventResponse(const QString& eventName,const QVariantList& data);
private: QString ok(const QJsonObject& extra={})const; QString error(const QString& message)const; void wireLogosModules(); WhistleblowerBackend m_backend; LogosAPI* m_api=nullptr; QScopedPointer<StorageModule> m_storage; QScopedPointer<DeliveryModule> m_delivery; bool m_modulesReady=false; QString m_lastUploadSessionId;};
