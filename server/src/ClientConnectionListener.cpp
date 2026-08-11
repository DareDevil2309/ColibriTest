#include "ClientConnectionListener.h"
#include <QTcpServer>
#include <QTcpSocket>

ClientConnectionListener::ClientConnectionListener(QTcpServer* server, QObject *parent)
:
QObject(parent),
server_(server)
{
  connect(server_, &QTcpServer::newConnection, this, &ClientConnectionListener::OnConnected);
}

void ClientConnectionListener::OnConnected() {
  if (!server_)
    return;

  QTcpSocket* socket = server_->nextPendingConnection();
  connect(socket, &QTcpSocket::disconnected, this, &ClientConnectionListener::OnDisconnected);
  emit clientConnected(socket);
}

void ClientConnectionListener::OnDisconnected() {
  QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());

  if (!socket)
    return;

  emit clientDisconnected(socket);
}
