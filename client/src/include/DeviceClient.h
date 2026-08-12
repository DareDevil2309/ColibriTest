#pragma once
#include <QObject>

class QTcpSocket;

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

private:
  const QString host = "127.0.0.1";
  const quint16 port = 12345;
  QTcpSocket* socket_;
};