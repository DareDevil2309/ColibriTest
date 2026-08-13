#pragma once
#include <QObject>

class QTcpServer;
class QTcpSocket;

class ConnectionListener : public QObject {
  Q_OBJECT

public:
  ConnectionListener(QTcpServer* server, QObject *parent = nullptr);
  ~ConnectionListener() = default;

signals:
  void socketConnected(QTcpSocket* socket);

private:
  QTcpServer* server_;
  
private slots:
  void OnConnected();
};