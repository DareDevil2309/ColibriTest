#pragma once
#include <QObject>

class QTcpSocket;
class QTimer;


class DeviceClient : public QObject {
  Q_OBJECT

public:
  DeviceClient(QObject* parent = nullptr);
  ~DeviceClient();

public slots:
  void start();
  void tryConnect();
  void onConnected();
  void onDisconnected();
  void onError();

private:
  const QString host = "127.0.0.1";
  const quint16 port = 12345;
  QTcpSocket* socket_ = nullptr;
  QTimer* reconnectTimer_ = nullptr;

private:
  void scheduleReconnect();
};