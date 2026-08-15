#include "ServerUiModel.h"
#include "ClientRegistry.h"
#include "ClientListener.h"
#include "Client.h"

ServerUiModel::ServerUiModel(ClientRegistry *const registry, ClientListener* const listener, QObject *parent) :
QObject(parent) {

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
}

ServerUiModel::~ServerUiModel() {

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
