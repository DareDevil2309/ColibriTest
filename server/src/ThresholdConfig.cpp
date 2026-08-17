#include "ThresholdConfig.h"
#include <QSettings>
#include <QMutexLocker>

ThresholdConfig::ThresholdConfig(QObject *parent) :
QObject(parent) {
  settings_ = new QSettings(
    QSettings::IniFormat,
    QSettings::UserScope,
    QStringLiteral("Colibri"),
    QStringLiteral("ColibriServer"),
    this);
  Load();
}

void ThresholdConfig::Load() {
  QMutexLocker lock(&mutex_);
  latencyMax_ = settings_->value("latency", latencyMax_).toDouble();
  packetLossMax_ = settings_->value("packet_loss", packetLossMax_).toDouble();
  cpuUsageMax_ = settings_->value("cpu_usage", cpuUsageMax_).toDouble();
  memoryUsageMax_ = settings_->value("memory_usage", memoryUsageMax_).toDouble();
  bandwidthMin_ = settings_->value("bandwidth", bandwidthMin_).toDouble();
}

const double ThresholdConfig::latency() const {
  QMutexLocker lock(&mutex_);
  return latencyMax_;
}

const double ThresholdConfig::packetLoss() const {
  QMutexLocker lock(&mutex_);
  return packetLossMax_;
}

const double ThresholdConfig::cpuUsage() const {
  QMutexLocker lock(&mutex_);
  return cpuUsageMax_;
}

const double ThresholdConfig::memoryUsage() const {
  QMutexLocker lock(&mutex_);
  return memoryUsageMax_;
}

const double ThresholdConfig::bandwidth() const {
  QMutexLocker lock(&mutex_);
  return bandwidthMin_;
}

void ThresholdConfig::ApplyAndSave(
  const double latency,
  const double packetLoss,
  const double cpuUsage,
  const double memoryUsage,
  const double bandwidth)
{
  QMutexLocker lock(&mutex_);
  latencyMax_ = latency;
  packetLossMax_ = packetLoss;
  cpuUsageMax_ = cpuUsage;
  memoryUsageMax_ = memoryUsage;
  bandwidthMin_ = bandwidth;
  
  settings_->setValue("latency", latencyMax_);
  settings_->setValue("packet_loss", packetLossMax_);
  settings_->setValue("cpu_usage", cpuUsageMax_);
  settings_->setValue("memory_usage", memoryUsageMax_);
  settings_->setValue("bandwidth", bandwidthMin_);
}
