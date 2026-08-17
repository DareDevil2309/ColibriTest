#include "TelemetryListener.h"
#include <QJsonObject>
#include "ClientRegistry.h"
#include "Client.h"
#include "Protocol.h"

TelemetryListener::TelemetryListener(
  ClientRegistry* const registry,
  QObject *parent) :
  
  QObject(parent) {

  connect(registry, &ClientRegistry::clientAdded, this, [this] (Client* const client) {
    connect(client, &Client::lineReceived, this, &TelemetryListener::onClientLine);
  });

  for (Client* client : registry->GetAll())
    connect(client, &Client::lineReceived, this, &TelemetryListener::onClientLine);
}

void TelemetryListener::parseError(quint64 id, const QString &error) {
}

void TelemetryListener::onClientLine(quint64 id, const QByteArray& data) {
    QJsonObject obj;
    QString err;

    if (!protocol::ParseLine(data,  &obj, &err)) {
      emit parseError(id, err);
      return;
    }

    const QString type = protocol::TypeOf(obj);

    if (type == protocol::kTypeNetworkMetrics ||
        type == protocol::kTypeDeviceStatus ||
        type == protocol::kTypeLog) {
          obj.insert("client_id", QString::number(id));
          emit telemetryParsed(obj);
        }
    else
      emit parseError(id, QStringLiteral("Unknown type: %1").arg(type));
}