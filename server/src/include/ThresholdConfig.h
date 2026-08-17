#pragma once
#include <QObject>

class QSettings;

class ThresholdConfig : public QObject {
  Q_OBJECT
  public:
  ThresholdConfig(QObject* parent = nullptr);
  ThresholdConfig(const ThresholdConfig&) = delete;
  ThresholdConfig(ThresholdConfig&&) = delete;
  ThresholdConfig& operator=(const ThresholdConfig&) = delete;
  ThresholdConfig& operator=(ThresholdConfig&&) = delete;
  ~ThresholdConfig() = default;

  const double latency() const {return latencyMax_;}
  void setLatency(const double value) {latencyMax_ = value;}
  const double packetLoss() const {return packetLossMax_;}
  void setPacketLoss(const double& value) {packetLossMax_ = value;}
  const double cpuUsage() const {return cpuUsageMax_;}
  void setCpuUsage(const double value) {cpuUsageMax_ = value;}
  const double memoryUsage() const {return memoryUsageMax_;}
  void setMemoryUsage(const double value) {memoryUsageMax_ = value;}
  const double bandwidth() const {return bandwidthMin_;}
  void setBandwidth(const double value) {bandwidthMin_ = value;}

  void Save();
  
  private:
  QSettings* settings_;
  double latencyMax_ = 100.0;
  double packetLossMax_ = 0.02;
  double cpuUsageMax_ = 80.0;
  double memoryUsageMax_ = 90.0;
  double bandwidthMin_ = 10;

  private:
  void Load();
};