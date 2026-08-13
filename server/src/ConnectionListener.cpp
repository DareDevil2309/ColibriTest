#include "ConnectionListener.h"
#include <QTcpServer>
#include <QTcpSocket>

ConnectionListener::ConnectionListener(QTcpServer* server, QObject *parent)
:
QObject(parent),
server_(server)
{
  connect(server_, &QTcpServer::newConnection, this, &ConnectionListener::OnConnected);
}

void ConnectionListener::OnConnected() {
  if (!server_)
    return;

  QTcpSocket* socket = server_->nextPendingConnection();
  emit socketConnected(socket);
}