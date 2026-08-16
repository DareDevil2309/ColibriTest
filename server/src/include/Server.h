#pragma once
#include <QObject>
#include <QTcpSocket>
#include "Client.h"

class QTcpServer;
class ConnectionListener;
class ClientRegistry;
class ClientListener;
class ServerUiModel;

class Server : public QObject {
  Q_OBJECT

public:
	Server(QObject *parent = nullptr);
  Server(const Server&) = delete;
  Server(Server&&) = delete;
  Server& operator=(const Server&) = delete;
  Server& operator=(Server&&) = delete;
	~Server();

  ServerUiModel* const GetUiModel() const { return uiModel_; }

private:
  QTcpServer* server_;
  ConnectionListener* connectionListener_;
  ClientListener* clientListener_;
  ClientRegistry* clientRegistry_;
  ServerUiModel* uiModel_;
};