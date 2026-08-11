#include "Server.h"
#include <QTcpServer>
#include "ClientConnectionListener.h"
#include "ClientRegistry.h"

Server::Server(QObject *parent)
: QObject(parent)
{
  server_ = new QTcpServer(this);
  listener_ = new ClientConnectionListener(server_, this);
  clientRegistry_ = new ClientRegistry(listener_, this);
}

void Server::Start()
{
  server_->listen(QHostAddress::LocalHost, 12345);
}

void Server::Stop()
{
  if(server_->isListening())
    server_->close();

  for (QTcpSocket* const socket : clientRegistry_->GetAll())
    socket->disconnectFromHost();
}
