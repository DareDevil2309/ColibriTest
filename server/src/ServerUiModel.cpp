#include "ServerUiModel.h"
#include <QJsonObject>
#include <QTime>
#include "ClientRegistry.h"
#include "ClientListener.h"
#include "TelemetryListener.h"
#include "ThresholdConfig.h"
#include "ThresholdConfigDialog.h"
#include "ThresholdChecker.h"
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

  thresholdChecker_ = new ThresholdChecker(thresholdConfig, this);
  connect(registry, &ClientRegistry::clientAdded, this, [this] (Client* client) {
    connect(client, &Client::statusChanged, this, [this, client] (ClientStatus status) {
      emit clientStatusChanged(
        QStringLiteral("%1").arg(client->GetId()),
        ClientStatusToString(client->GetStatus())
      );
    });

    QString clientId = QString::number(client->GetId());
    QString address = client->GetAddress();
    emit logAdded(QStringLiteral("Client %1 (%2) connected").arg(clientId).arg(address));
    emit clientConnected(
      QStringLiteral("%1").arg(clientId),
      address,
      ClientStatusToString(client->GetStatus()));
  });

  connect(registry, &ClientRegistry::clientRemoved, this, [this] (quint64 id) {
    emit logAdded(QStringLiteral("Client %1 disconnected").arg(id));
    emit clientDisconnected(QStringLiteral("%1").arg(id));
  });

  connect(clientListener, &ClientListener::statusChanged, this, [this] (const ListenerStatus status) {
    emit clientListenerStatusChanged(ClientListenerStatusToString(status));
  });

  connect(telemetryListener, &TelemetryListener::telemetryParsed, this, &ServerUiModel::onTelemetryParsed);
  
  connect(telemetryListener, &TelemetryListener::parseError, this,
  [this](quint64 id, const QString& error) {
    emit logAdded(QStringLiteral("Client %1: invalid JSON: %2")
      .arg(id).arg(error));
  });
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

  // Server-side WARN lines for event log (not a client Log packet).
  QString err;
  thresholdChecker_->Check(type, obj, err);
  if (!err.isEmpty())
    emit logAdded(err);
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