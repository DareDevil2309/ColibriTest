#pragma once
#include <QObject>

class ClientRegistry;

enum class ListenerStatus {
  Running,
  Run,
  Stopping,
  Stop
};

class ClientListener : public QObject {
  Q_OBJECT
  
  public:
  ClientListener(ClientRegistry* const registry, QObject* parent = nullptr);
  ~ClientListener();
  
  signals:
  void statusChanged(ListenerStatus status);
  
  public slots:
  void StartListen();
  void StopListen();
  
  private:
  ClientRegistry* registry_;
  ListenerStatus status_;
  
  private:
  void ChangeStatus(ListenerStatus newStatus);
};