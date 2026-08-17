#include "ThresholdConfig.h"
#include <QSettings>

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
  latencyMax_ = settings_->value("latency", latencyMax_).toDouble();
  packetLossMax_ = settings_->value("packet_loss", packetLossMax_).toDouble();
  cpuUsageMax_ = settings_->value("cpu_usage", cpuUsageMax_).toDouble();
  memoryUsageMax_ = settings_->value("memory_usage", memoryUsageMax_).toDouble();
  bandwidthMin_ = settings_->value("bandwidth", bandwidthMin_).toDouble();
}

void ThresholdConfig::Save() {
  settings_->setValue("latency", latencyMax_);
  settings_->setValue("packet_loss", packetLossMax_);
  settings_->setValue("cpu_usage", cpuUsageMax_);
  settings_->setValue("memory_usage", memoryUsageMax_);
  settings_->setValue("bandwidth", bandwidthMin_);
}