#include "ServerUiModel.h"
#include <QJsonObject>
#include <QTime>
#include "ClientRegistry.h"
#include "ClientListener.h"
#include "TelemetryListener.h"
#include "ThresholdConfig.h"
#include "ThresholdConfigDialog.h"
#include "Client.h"
#include "Protocol.h"

ServerUiModel::ServerUiModel(
  ClientRegistry *const registry,
  ClientListener* const clientListener,
  TelemetryListener* const telemetryListener,
  ThresholdConfig* const thresholdConfig,  
  QObject *parent) :

  QObject(parent),
  clientListener_(clientListener),
  thresholdConfig_(thresholdConfig) {

  connect(registry, &ClientRegistry::clientAdded, this, [this] (Client* client) {
    connect(client, &Client::statusChanged, this, [this, client] (ClientStatus status) {
      emit clientStatusChanged(
        QStringLiteral("%1").arg(client->GetId()),
        ClientStatusToString(client->GetStatus())
      );
    });

    emit clientConnected(
      QStringLiteral("%1").arg(client->GetId()),
      client->GetAddress(),
      ClientStatusToString(client->GetStatus()));
  });

  connect(registry, &ClientRegistry::clientRemoved, this, [this] (quint64 id) {
    emit clientDisconnected(QStringLiteral("%1").arg(id));
  });

  connect(clientListener, &ClientListener::statusChanged, this, [this] (const ListenerStatus status) {
    emit clientListenerStatusChanged(ClientListenerStatusToString(status));
  });

  connect(telemetryListener, &TelemetryListener::telemetryParsed, this, &ServerUiModel::onTelemetryParsed);
}

void ServerUiModel::ToggleStartStop() {
  clientListener_->ToggleListen();
}

void ServerUiModel::onTelemetryParsed(const QJsonObject& obj) {
  const QString type = protocol::TypeOf(obj);

  emit telemetryRowAdded(
    obj.value("client_id").toString(),
    QTime::currentTime().toString("hh:mm:ss"),
    type,
    FormatPayload(obj, type)
  );
}

QString ServerUiModel::ClientStatusToString(const ClientStatus status) const
{
  switch (status) {
    case ClientStatus::Disconnected:
      return QStringLiteral("Disconnected");
    case ClientStatus::Connected:
      return QStringLiteral("Connected");
    default:
      return QStringLiteral("Unknown");
  }
}

QString ServerUiModel::ClientListenerStatusToString(const ListenerStatus status) const {
  switch (status) {
    case ListenerStatus::Run :
      return QStringLiteral("Stop");
    case ListenerStatus::Stop :
      return QStringLiteral("Start");
  }

  return QString();
}

QString ServerUiModel::FormatPayload(const QJsonObject &obj, const QString &type) const {
  if (type == protocol::kTypeNetworkMetrics) {
    return QStringLiteral("bandwidth=%1; latency=%2; packet_loss=%3")
      .arg(obj.value(QStringLiteral("bandwidth")).toDouble())
      .arg(obj.value(QStringLiteral("latency")).toDouble())
      .arg(obj.value(QStringLiteral("packet_loss")).toDouble());
  }
  else if (type == protocol::kTypeDeviceStatus) {
    return QStringLiteral("uptime=%1; cpu_usage=%2; memory_usage=%3")
      .arg(obj.value(QStringLiteral("uptime")).toDouble())
      .arg(obj.value(QStringLiteral("cpu_usage")).toDouble())
      .arg(obj.value(QStringLiteral("memory_usage")).toDouble());
  }
  else if (type == protocol::kTypeLog) {
    return QStringLiteral("severity=%1; message=%2")
      .arg(obj.value(QStringLiteral("severity")).toString())
      .arg(obj.value(QStringLiteral("message")).toString());
  }
  
  return QString();
}

void ServerUiModel::OpenThresholdConfigDialog()
{
  ThresholdConfigDialog dialog(thresholdConfig_);
  dialog.exec();
}
