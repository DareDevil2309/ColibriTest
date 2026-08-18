#pragma once
#include <QObject>

class QTcpSocket;
class QTimer;
namespace telemetry {
  class TelemetryGenerator;
  class TelemetrySender;
}

enum class DeviceState {None, Connecting, WaitAck, Idle, Running, Retry, Disconnected};

// Console device: connect → Ack → Idle; Start/Stop toggles telemetry; reconnect every 5s.
class DeviceClient : public QObject {
  Q_OBJECT

public:
  DeviceClient(QObject* parent = nullptr);
  DeviceClient(const DeviceClient&) = delete;
  DeviceClient(DeviceClient&&) = delete;
  DeviceClient& operator=(const DeviceClient&) = delete;
  DeviceClient& operator=(DeviceClient&&) = delete;
  ~DeviceClient();

public slots:
  void start();
  void tryConnect();
  void onConnected();
  void onReadyRead();
  void onDisconnected();
  void onError();

private:
  const QString host = "127.0.0.1";
  const quint16 port = 12345;
  QTcpSocket* socket_ = nullptr;
  QTimer* reconnectTimer_ = nullptr;
  telemetry::TelemetryGenerator* telemetryGenerator_ = nullptr;
  telemetry::TelemetrySender* telemetrySender_ = nullptr;

private:
  void ScheduleReconnect();
  void ChangeState(const DeviceState state);
  bool IsStateAllowed(const DeviceState from, const DeviceState to);
  QString DeviceStateToString(const DeviceState state);
  DeviceState state_ = DeviceState::None;
};