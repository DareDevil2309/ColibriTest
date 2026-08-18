#pragma once
#include <QObject>

class QTcpServer;
class QTcpSocket;

// Forwards QTcpServer::newConnection as socketConnected.
class ConnectionListener : public QObject {
  Q_OBJECT

public:
  ConnectionListener(QTcpServer* server, QObject *parent = nullptr);
  ConnectionListener(const ConnectionListener&) = delete;
  ConnectionListener(ConnectionListener&&) = delete;
  ConnectionListener& operator=(const ConnectionListener&) = delete;
  ConnectionListener& operator=(ConnectionListener&&) = delete;
  ~ConnectionListener() = default;

signals:
  void socketConnected(QTcpSocket* socket);

private:
  QTcpServer* server_;
  
private slots:
  void OnConnected();
};