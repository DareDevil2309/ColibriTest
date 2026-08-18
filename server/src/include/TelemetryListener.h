#pragma once
#include <QObject>

class ClientRegistry;
class QJsonObject;

// Parses client JSON lines; forwards known telemetry or parseError.
class TelemetryListener : public QObject {
  Q_OBJECT
  
  public:
    TelemetryListener(
      ClientRegistry* const registry,
      QObject* parent = nullptr);
    TelemetryListener(const TelemetryListener&) = delete;
    TelemetryListener(TelemetryListener&&) = delete;
    TelemetryListener& operator=(const TelemetryListener&) = delete;
    TelemetryListener& operator=(TelemetryListener&&) = delete;
    ~TelemetryListener() = default;

  signals:
    void telemetryParsed(const QJsonObject& obj);
    void parseError(quint64 id, const QString& error);
  private slots:
    void onClientLine(quint64 id, const QByteArray& data);
};