#pragma once
#include <QObject>

class ClientRegistry;

enum class ListenerStatus {
  Run,
  Stop
};

// Broadcasts Start/Stop to all clients (GUI Start/Stop button).
class ClientListener : public QObject {
  Q_OBJECT
  
  public:
  ClientListener(ClientRegistry* const registry, QObject* parent = nullptr);
  ClientListener(const ClientListener&) = delete;
  ClientListener(ClientListener&&) = delete;
  ClientListener& operator=(const ClientListener&) = delete;
  ClientListener& operator=(ClientListener&&) = delete;
  ~ClientListener() = default;
  const ListenerStatus status() const {return status_;}
  
  signals:
  void statusChanged(ListenerStatus status);
  
  public slots:
  void ToggleListen();
  
  private:
  ClientRegistry* registry_;
  ListenerStatus status_ = ListenerStatus::Stop;
  
  private:
  void ChangeStatus(ListenerStatus status);
};