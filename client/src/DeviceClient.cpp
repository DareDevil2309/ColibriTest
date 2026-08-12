#include "DeviceClient.h"
#include <QTcpSocket>
#include <QStringLiteral>

DeviceClient::DeviceClient(QObject *parent) {
  socket_ = new QTcpSocket(this);
  connect(socket_, &QTcpSocket::connected, this, &DeviceClient::onConnected);
  connect(socket_, &QTcpSocket::disconnected, this, &DeviceClient::onDisconnected);
}

DeviceClient::~DeviceClient() {
}

void DeviceClient::start() {
  qInfo().noquote() << QStringLiteral("Client starting...");
  tryConnect();
}

void DeviceClient::tryConnect() {
  if (socket_->state() != QAbstractSocket::UnconnectedState)
    return;
  
  qInfo().noquote() << QStringLiteral("Connecting to %1:%2...")
    .arg(host)
    .arg(port);

  socket_->connectToHost(host, port);
}

void DeviceClient::onConnected() {
  qInfo().noquote() << QStringLiteral("TCP connected, waiting for start...");
}

void DeviceClient::onDisconnected() {
  qInfo().noquote() << QStringLiteral("Disconnected from server");
}
