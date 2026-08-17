#include "Server.h"
#include <QTcpServer>
#include "ConnectionListener.h"
#include "ClientRegistry.h"
#include "ClientListener.h"
#include "TelemetryListener.h"
#include "ServerUiModel.h"
#include "ThresholdConfig.h"

Server::Server(QObject *parent)
: QObject(parent)
{
  server_ = new QTcpServer(this);
  connectionListener_ = new ConnectionListener(server_, this);
  clientRegistry_ = new ClientRegistry(connectionListener_, this);
  clientListener_ = new ClientListener(clientRegistry_, this);
  telemetryListener_ = new TelemetryListener(clientRegistry_, this);
  thresholdConfig_ = new ThresholdConfig(this);
  uiModel_ = new ServerUiModel(clientRegistry_, clientListener_, telemetryListener_, thresholdConfig_, this);
}

Server::~Server() {
}

void Server::Start() {
  if (!server_->isListening())
    server_->listen(QHostAddress::LocalHost, 12345);
}

void Server::Stop() {
  for (Client* const client : clientRegistry_->GetAll())
    client->Disconnect();
  if(server_->isListening())
    server_->close();
}