#pragma once
#include <QObject>
#include <QMap>

class ConnectionListener;
class QTcpSocket;
class Client;

// Active sessions by id; assigns client_id on accept.
class ClientRegistry : public QObject {
  Q_OBJECT

public:
  ClientRegistry(ConnectionListener* const listsner, QObject* parent = nullptr);
  ClientRegistry(const ClientRegistry&) = delete;
  ClientRegistry(ClientRegistry&&) = delete;
  ClientRegistry& operator=(const ClientRegistry&) = delete;
  ClientRegistry& operator=(ClientRegistry&&) = delete;
  ClientRegistry() = delete;
  ~ClientRegistry() = default;

  QList<Client*> GetAll() const {
    return clients_.values();
  }

signals:
  void clientAdded(Client* const client);
  void clientRemoved(quint64 id);

private:
  QMap<quint64, Client*> clients_;
  quint64 next_client_id_ = 0;

private slots:
  void AddClient(QTcpSocket* const socket);
  void OnClientDisconnected(quint64 id);
};