#pragma once
#include <QObject>
#include <QTcpSocket>

class QTcpServer;
class ClientConnectionListener;
class ClientRegistry;

class Server : public QObject {
  Q_OBJECT

public:
	Server(QObject *parent = nullptr);
  Server(const Server&) = delete;
  Server& operator=(const Server&) = delete;
  Server& operator=(Server&&) = delete;
	~Server() = default;

  void Start();
  void Stop();

private:
  QTcpServer* server_;
  ClientConnectionListener* listener_;
  ClientRegistry* clientRegistry_;
};