#pragma once
#include <QObject>

class QJsonObject;
class ClientRegistry;
class ClientListener;
class TelemetryListener;
class ThresholdConfig;
class ThresholdChecker;
enum class ClientStatus;
enum class ListenerStatus;

// Bridges server-side events to MainWindow (tables / event log).
class ServerUiModel : public QObject {
  Q_OBJECT
  
  public:
  ServerUiModel(
    ClientRegistry* const registry,
    ClientListener* const clientListener,
    TelemetryListener* const telemetryListener,
    ThresholdConfig* const thresholdConfig,
    QObject* parent = nullptr);
  ServerUiModel(const ServerUiModel&) = delete;
  ServerUiModel(ServerUiModel&&) = delete;
  ServerUiModel& operator=(const ServerUiModel&) = delete;
  ServerUiModel& operator=(ServerUiModel&&) = delete;
  ~ServerUiModel() = default;

  ThresholdConfig* config() const {return thresholdConfig_;}
  
  public slots:
  void ToggleStartStop();
  
  signals:
  void clientConnected(const QString& id, const QString& address, const QString& status);
  void clientDisconnected(const QString& id);
  void clientStatusChanged(const QString& id, const QString& status);
  void clientListenerStatusChanged(const QString& status);
  void telemetryRowAdded(const QString& id, const QString& time, const QString& type, const QString& data);
  void logAdded(const QString& log);
  
  private:
  ClientListener* clientListener_;
  ThresholdConfig* thresholdConfig_;
  ThresholdChecker* thresholdChecker_;

  private slots:
  void onTelemetryParsed(const QJsonObject& obj);
  
  private:
  QString ClientStatusToString(const ClientStatus status) const;
  QString ClientListenerStatusToString(const ListenerStatus status) const;
  QString FormatPayload(const QJsonObject& obj, const QString& type) const;
};