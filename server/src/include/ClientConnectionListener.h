#pragma once
#include <memory>
#include <QObject>

class QTcpServer;
class QTcpSocket;

class ClientConnectionListener : public QObject {
  Q_OBJECT

public:
  ClientConnectionListener(QTcpServer* server, QObject *parent = nullptr);
  ~ClientConnectionListener() = default;

signals:
  void clientConnected(QTcpSocket* socket);
  void clientDisconnected(QTcpSocket* socket);

private:
  QTcpServer* server_;
  
private slots:
  void OnConnected();
  void OnDisconnected();
};