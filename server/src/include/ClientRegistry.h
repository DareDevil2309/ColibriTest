#pragma once
#include <memory>
#include <QObject>
#include <QMap>

class ClientConnectionListener;
class QTcpSocket;

class ClientRegistry : public QObject {
  Q_OBJECT

public:
  ClientRegistry(ClientConnectionListener* listsner, QObject* parent = nullptr);
  ClientRegistry(const ClientRegistry&) = delete;
  ClientRegistry& operator=(const ClientRegistry&) = delete;
  ClientRegistry& operator=(ClientRegistry&&) = delete;
  ClientRegistry() = delete;
  ~ClientRegistry() = default;

  QList<QTcpSocket*> GetAll() const {
    return clients_.values();
  }

private:
  QMap<quint64, QTcpSocket*> clients_;
  quint64 next_client_id_ = 0;

private slots:
  void OnClientConnected(QTcpSocket* socket);
  void OnClientDisconnected(QTcpSocket* socket);
};