#include "Client.h"
#include <QTcpSocket>
#include "Protocol.h"

Client::Client(
  quint64 id,
  QTcpSocket* const socket,
  QObject* parent) :

  QObject(parent),
  id_(id),
  socket_(socket) {
  
  connect(socket_, &QTcpSocket::disconnected, this, &Client::Disconnect);
  
  if (socket_->state() == QAbstractSocket::ConnectedState)
    ChangeStatus(ClientStatus::Connected);
  else {
    connect(socket_, &QTcpSocket::connected, this, &Client::OnConnected);
  }
  
  socket_->flush();
}

void Client::OnConnected() {
  ChangeStatus(ClientStatus::Connected);
}

void Client::Disconnect() {
  // Registry may deleteLater(this); statusChanged still runs while object is alive.
  emit disconnected(id_);
  socket_->disconnectFromHost();
  socket_->deleteLater();
  ChangeStatus(ClientStatus::Disconnected);
}

void Client::Ack() {
  socket_->write(protocol::MakeConnectionAck(id_));
}

void Client::Start() {
  socket_->write(protocol::MakeStart());
  // Telemetry only after Start (not during WaitAck).
  connect(socket_, &QTcpSocket::readyRead, this, &Client::onReadyRead);
}

void Client::Stop() {
  socket_->write(protocol::MakeStop());
}

void Client::onReadyRead() {
  while (socket_->canReadLine()){ 
    const QByteArray line = socket_->readLine().trimmed();

    if (line.isEmpty())
      continue;

    emit lineReceived(id_, line);
  }
}

void Client::ChangeStatus(ClientStatus newStatus) {
  if (status_ != newStatus) {
    status_ = newStatus;
    emit statusChanged(status_);
  }
}

QString Client::GetAddress() const {
  if (socket_)
    return QStringLiteral("%1:%2")
      .arg(socket_->peerAddress().toString())
      .arg(socket_->peerPort());
  
  return QString();
}