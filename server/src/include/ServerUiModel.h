#pragma once
#include <QObject>

class ClientRegistry;
class ClientListener;
class Server;
enum class ClientStatus;

class ServerUiModel : public QObject {
  Q_OBJECT
  
  public:
  ServerUiModel(ClientRegistry* const registry, ClientListener* const listener, QObject* parent = nullptr);
  ~ServerUiModel();
  
  signals:
  void clientConnected(const QString& id, const QString& address, const QString& status);
  void clientDisconnected(const QString& id);
  void clientStatusChanged(const QString& id, const QString& status);
  
  private:
  Server* server_;
  QString ClientStatusToString(const ClientStatus status) const;
};