#include "DeviceClient.h"
#include <QTcpSocket>
#include <QStringLiteral>
#include <QTimer>
#include "Protocol.h"
#include "Telemetry/TelemetryGenerator.h"
#include "Telemetry/TelemetrySender.h"

DeviceClient::DeviceClient(QObject *parent) {
  socket_ = new QTcpSocket(this);
  reconnectTimer_ = new QTimer(this);
  telemetryGenerator_ = new telemetry::TelemetryGenerator(this);
  telemetrySender_ = new telemetry::TelemetrySender(telemetryGenerator_, socket_, this);
  connect(socket_, &QTcpSocket::connected, this, &DeviceClient::onConnected);
  connect(socket_, &QAbstractSocket::errorOccurred, this, [this](const QAbstractSocket::SocketError& error) {onError();});
  connect(socket_, &QTcpSocket::readyRead, this, &DeviceClient::onReadyRead);
  connect(socket_, &QTcpSocket::disconnected, this, &DeviceClient::onDisconnected);
  connect(reconnectTimer_, &QTimer::timeout, this, [this]() {ChangeState(DeviceState::Connecting);});
}

DeviceClient::~DeviceClient() {
  ChangeState(DeviceState::Disconnected);
}

void DeviceClient::start() {
  qInfo().noquote() << QStringLiteral("Client starting...");
  ChangeState(DeviceState::Connecting);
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
  qInfo().noquote() << QStringLiteral("TCP connected, waiting for ack...");

  ChangeState(DeviceState::WaitAck);

  if (reconnectTimer_->isActive())
    reconnectTimer_->stop();
}

void DeviceClient::onReadyRead() {
  while (socket_->canReadLine()) {
    const QByteArray line = socket_->readLine().trimmed();

    if (line.isEmpty())
      continue;

    QJsonObject obj;
    QString err;

    if (!protocol::ParseLine(line,  &obj, &err)) {
      qWarning().noquote() << err;
      continue;
    }

    const QString type = protocol::TypeOf(obj);

    if (type == protocol::kTypeConnectionAck) {
      ChangeState(DeviceState::Idle);
      qInfo().noquote() << "Ack:" << obj;
    }
    else if (type == protocol::kTypeStart) {
      ChangeState(DeviceState::Running);
      qInfo().noquote() << "Start:" << obj;
    }
    else if (type == protocol::kTypeStop) {
      ChangeState(DeviceState::Idle);
      qInfo().noquote() << "Stop:" << obj;
    }
  }
}

void DeviceClient::onDisconnected() {
  qInfo().noquote() << QStringLiteral("Disconnected from server");
    ChangeState(DeviceState::Retry);
}

void DeviceClient::onError() {
    if (socket_->state() == QAbstractSocket::UnconnectedState) {
        qWarning().noquote() << QStringLiteral("Socket error: %1").arg(socket_->errorString());
        ChangeState(DeviceState::Retry);
    }
}

void DeviceClient::ScheduleReconnect() {
    if (reconnectTimer_->isActive())
        return;

    qInfo().noquote() << QStringLiteral("Retry in 5 sec...");
    reconnectTimer_->start(5000);
}

void DeviceClient::ChangeState(const DeviceState state) {
  if (IsStateAllowed(state_, state)) {
    state_ = state;

    if (state_ == DeviceState::Retry) {
      telemetryGenerator_->Stop();
      ScheduleReconnect();
    }
    else if (state_ == DeviceState::Connecting)
      tryConnect();
    else if (state_ == DeviceState::Disconnected && reconnectTimer_->isActive())
      reconnectTimer_->stop();

    if (state_ == DeviceState::Running)
      telemetryGenerator_->Start();
    else
      telemetryGenerator_->Stop();
  }
  else {
    qWarning().noquote() << QStringLiteral("Cannot change state from %1 to %2")
      .arg(DeviceStateToString(state_))
      .arg(DeviceStateToString(state));
  }
}

bool DeviceClient::IsStateAllowed(const DeviceState from, const DeviceState to) {
  switch (from) {
    case DeviceState::None:
      return to == DeviceState::Connecting;
    case DeviceState::Connecting:
      return
        to == DeviceState::WaitAck ||
        to == DeviceState::Retry ||
        to == DeviceState::Disconnected;
    case DeviceState::WaitAck:
      return
        to == DeviceState::Idle ||
        to == DeviceState::Retry ||
        to == DeviceState::Disconnected;
    case DeviceState::Idle:
      return
        to == DeviceState::Running ||
        to == DeviceState::Retry ||
        to == DeviceState::Disconnected;
    case DeviceState::Running:
      return
        to == DeviceState::Idle ||
        to == DeviceState::Retry ||
        to == DeviceState::Disconnected;
    case DeviceState::Retry:
      return
        to == DeviceState::Connecting ||
        to == DeviceState::Disconnected;
    case DeviceState::Disconnected:
      return false;
  }

  return false;
}

QString DeviceClient::DeviceStateToString(const DeviceState state) {
  switch (state) {
    case DeviceState::None:
      return QStringLiteral("None");
    case DeviceState::Connecting:
      return QStringLiteral("Connecting");
    case DeviceState::WaitAck:
      return QStringLiteral("WaitAck");
    case DeviceState::Idle:
      return QStringLiteral("Idle");
    case DeviceState::Running:
      return QStringLiteral("Running");
    case DeviceState::Retry:
      return QStringLiteral("Retry");
    case DeviceState::Disconnected:
      return QStringLiteral("Disconnected");
  }

  return QString();
}
