#include "DeviceClient.h"
#include <QTcpSocket>
#include <QStringLiteral>
#include <QTimer>

DeviceClient::DeviceClient(QObject *parent) {
  socket_ = new QTcpSocket(this);
  reconnectTimer_ = new QTimer();
  connect(socket_, &QTcpSocket::connected, this, &DeviceClient::onConnected);
  connect(socket_, &QTcpSocket::disconnected, this, &DeviceClient::onDisconnected);
  connect(reconnectTimer_, &QTimer::timeout, this, &DeviceClient::tryConnect);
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

  if (reconnectTimer_->isActive())
    reconnectTimer_->stop();
}

void DeviceClient::onDisconnected() {
  qInfo().noquote() << QStringLiteral("Disconnected from server");
    scheduleReconnect();
}

void DeviceClient::onError()
{
    if (socket_->state() == QAbstractSocket::UnconnectedState) {
        qWarning().noquote() << QStringLiteral("Socket error: %1").arg(socket_->errorString());
    }
}

void DeviceClient::scheduleReconnect()
{
    if (reconnectTimer_->isActive())
        return;

    qInfo().noquote() << QStringLiteral("Retry in 5 sec...");
    reconnectTimer_->start(5000);
}
