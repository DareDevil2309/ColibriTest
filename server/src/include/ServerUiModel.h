#pragma once
#include <QObject>

class ClientRegistry;
class ClientListener;
enum class ClientStatus;
enum class ListenerStatus;

class ServerUiModel : public QObject {
  Q_OBJECT
  
  public:
  ServerUiModel(ClientRegistry* const registry, ClientListener* const listener, QObject* parent = nullptr);
  ServerUiModel(const ServerUiModel&) = delete;
  ServerUiModel(ServerUiModel&&) = delete;
  ServerUiModel& operator=(const ServerUiModel&) = delete;
  ServerUiModel& operator=(ServerUiModel&&) = delete;
  ~ServerUiModel() = default;

  public slots:
  void ToggleStartStop();
  
  signals:
  void clientConnected(const QString& id, const QString& address, const QString& status);
  void clientDisconnected(const QString& id);
  void clientStatusChanged(const QString& id, const QString& status);
  void clientListenerStatusChanged(const QString& status);
  
  private:
  ClientListener* clientListener_;
  QString ClientStatusToString(const ClientStatus status) const;
  QString ClientListenerStatusToString(const ListenerStatus status) const;
};