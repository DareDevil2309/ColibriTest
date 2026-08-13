#pragma once
#include <QObject>
#include <QTcpSocket>
#include "Client.h"

class QTcpServer;
class ConnectionListener;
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

signals:
  void clientConnected(quint64 id, const QString& address, const QString& status);
  void clientDisconnected(quint64 id);
  void clientStatusChanged(quint64 id, const QString& status);

private:
  QTcpServer* server_;
  ConnectionListener* listener_;
  ClientRegistry* clientRegistry_;

private slots:
  void OnClientAdded(Client* const client);
  void OnClientRemoved(quint64 id);
  void OnClientStatusChanged(quint64 id, const ClientStatus status);

private:
  QString ClientStatusToString(const ClientStatus status) const;
};