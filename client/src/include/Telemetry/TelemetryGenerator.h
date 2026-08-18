#pragma once
#include <vector>
#include <QObject>
#include <QByteArray>

class QTcpSocket;
class QTimer;
class QElapsedTimer;
class QRandomGenerator;

namespace telemetry {
  class ITelemetry;

  // Random NetworkMetrics / DeviceStatus / Log every 10–100 ms while Running.
  class TelemetryGenerator : public QObject {
    Q_OBJECT
    
  public:
    TelemetryGenerator(QObject* parent = nullptr);
    TelemetryGenerator(const TelemetryGenerator&) = delete;
    TelemetryGenerator(TelemetryGenerator&&) = delete;
    TelemetryGenerator& operator=(const TelemetryGenerator&) = delete;
    TelemetryGenerator& operator=(TelemetryGenerator&&) = delete;
    ~TelemetryGenerator();

    void Start();
    void Stop();

  signals:
    void generated(const QByteArray data);

  private:
    std::vector<ITelemetry*> telemetries_;
    QTimer* sendTimer_;
    QElapsedTimer* uptimeTimer_;
    QRandomGenerator* random_;
    bool isStarted_ = false;

  private slots:
    void onSendTimerFinished();
    void restart();

  private:
    void Generate();
  };
}