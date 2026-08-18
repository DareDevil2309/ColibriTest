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

// Owns TCP accept path, clients, telemetry ingest and UI model facade.
// Intended to live on a worker QThread (listen only in Start()).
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
  void Start();  // bind :12345 — call after moveToThread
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