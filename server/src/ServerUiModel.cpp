#include "ServerUiModel.h"
#include "ClientRegistry.h"
#include "ClientListener.h"
#include "Client.h"

ServerUiModel::ServerUiModel(ClientRegistry *const registry, ClientListener* const listener, QObject *parent) :
QObject(parent),
clientListener_(listener) {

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

  connect(listener, &ClientListener::statusChanged, this, [this] (const ListenerStatus status) {
    emit clientListenerStatusChanged(ClientListenerStatusToString(status));
  });
}

ServerUiModel::~ServerUiModel() {

}

void ServerUiModel::ToggleStartStop() {
  clientListener_->ToggleListen();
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
