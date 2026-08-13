#include "Server.h"
#include <QTcpServer>
#include "ConnectionListener.h"
#include "ClientRegistry.h"

Server::Server(QObject *parent)
: QObject(parent)
{
  server_ = new QTcpServer(this);
  listener_ = new ConnectionListener(server_, this);
  clientRegistry_ = new ClientRegistry(listener_, this);
  connect(clientRegistry_, &ClientRegistry::clientAdded, this, &Server::OnClientAdded);
  connect(clientRegistry_, &ClientRegistry::clientRemoved, this, &Server::OnClientRemoved);
}

void Server::Start()
{
  server_->listen(QHostAddress::LocalHost, 12345);
}

void Server::Stop()
{
  if(server_->isListening())
    server_->close();

  for (Client* const client : clientRegistry_->GetAll())
    client->Disconnect();
}

void Server::OnClientAdded(Client* const client)
{
  connect(client, &Client::statusChanged, this, [this, client](ClientStatus status) {
    OnClientStatusChanged(client->GetId(), status);
  });

  emit clientConnected(client->GetId(), client->GetAddress(), ClientStatusToString(client->GetStatus()));
}

void Server::OnClientRemoved(quint64 id)
{
  emit clientDisconnected(id);
}

void Server::OnClientStatusChanged(quint64 id, const ClientStatus status)
{
  emit clientStatusChanged(id, ClientStatusToString(status));
}

QString Server::ClientStatusToString(const ClientStatus status) const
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
