#include "Server.h"
#include <QTcpServer>
#include "ConnectionListener.h"
#include "ClientRegistry.h"
#include "ClientListener.h"
#include "TelemetryListener.h"
#include "ServerUiModel.h"

Server::Server(QObject *parent)
: QObject(parent)
{
  server_ = new QTcpServer(this);
  connectionListener_ = new ConnectionListener(server_, this);
  clientRegistry_ = new ClientRegistry(connectionListener_, this);
  clientListener_ = new ClientListener(clientRegistry_, this);
  telemetryListener_ = new TelemetryListener(clientRegistry_, this);
  uiModel_ = new ServerUiModel(clientRegistry_, clientListener_, telemetryListener_, this);
  server_->listen(QHostAddress::LocalHost, 12345);
}

Server::~Server()
{
  if(server_->isListening())
    server_->close();

  for (Client* const client : clientRegistry_->GetAll())
    client->Disconnect();
}