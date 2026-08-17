#pragma once
#include <QObject>
#include <QTcpSocket>
#include "Client.h"

class QTcpServer;
class ConnectionListener;
class ClientRegistry;
class ClientListener;
class TelemetryListener;
class ServerUiModel;
class ThresholdConfig;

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
  
public slots:
  void Start();
  void Stop();

private:
  QTcpServer* server_ = nullptr;
  ConnectionListener* connectionListener_ = nullptr;
  ClientListener* clientListener_ = nullptr;
  TelemetryListener* telemetryListener_ = nullptr;
  ClientRegistry* clientRegistry_ = nullptr;
  ServerUiModel* uiModel_ = nullptr;
  ThresholdConfig* thresholdConfig_ = nullptr;
};