#pragma once
#include <QObject>
#include <QMutex>

class QSettings;

// Metric thresholds (QSettings). Mutex: GUI ApplyAndSave vs worker Checker.
class ThresholdConfig : public QObject {
  Q_OBJECT
  public:
  ThresholdConfig(QObject* parent = nullptr);
  ThresholdConfig(const ThresholdConfig&) = delete;
  ThresholdConfig(ThresholdConfig&&) = delete;
  ThresholdConfig& operator=(const ThresholdConfig&) = delete;
  ThresholdConfig& operator=(ThresholdConfig&&) = delete;
  ~ThresholdConfig() = default;

  const double latency() const;
  const double packetLoss() const;
  const double cpuUsage() const;
  const double memoryUsage() const;
  const double bandwidth() const;

  // Atomic update of all fields + persist.
  void ApplyAndSave(
    const double latency,
    const double packetLoss,
    const double cpuUsage,
    const double memoryUsage,
    const double bandwidth);
  
  private:
  mutable QMutex mutex_;
  QSettings* settings_;
  double latencyMax_ = 100.0;
  double packetLossMax_ = 0.02;
  double cpuUsageMax_ = 80.0;
  double memoryUsageMax_ = 90.0;
  double bandwidthMin_ = 10;

  private:
  void Load();
};