#include "ThresholdChecker.h"
#include "ThresholdConfig.h"
#include "Protocol.h"

ThresholdChecker::ThresholdChecker(ThresholdConfig* const config, QObject *parent) :
QObject(parent),
config_(config) {
  
}

void ThresholdChecker::Check(const QString& type, const QJsonObject& data, QString& warn) {
  const QString client = QStringLiteral("Client %1").arg(data.value("client_id").toString());

  if (type == protocol::kTypeNetworkMetrics) {
    const double bandwidth = data.value("bandwidth").toDouble();
    const double bandwidthMin = config_->bandwidth();

    if (bandwidth < bandwidthMin)
      warn.append(QStringLiteral("%1: Bandwidth WARN: %2 (min %3)\n").arg(client).arg(bandwidth).arg(bandwidthMin));
    
    const double latency = data.value("latency").toDouble();
    const double latencyMax = config_->latency();

    if (latency > latencyMax)
      warn.append(QStringLiteral("%1: Latency WARN: %2 (max %3)\n").arg(client).arg(latency).arg(latencyMax));
    
    const double packetLoss = data.value("packet_loss").toDouble();
    const double packetLossMax = config_->packetLoss();
    
    if (packetLoss > packetLossMax)
      warn.append(QStringLiteral("%1: Packet loss WARN: %2 (max %3)\n").arg(client).arg(packetLoss).arg(packetLossMax));
    }
    else if (type == protocol::kTypeDeviceStatus) {
      const double cpuUsage = data.value("cpu_usage").toDouble();
      const double cpuUsageMax = config_->cpuUsage();
      
      if (cpuUsage > cpuUsageMax)
        warn.append(QStringLiteral("%1: CPU usage WARN: %2 (max %3)\n").arg(client).arg(cpuUsage).arg(cpuUsageMax));

      const double memoryUsage = data.value("memory_usage").toDouble();
      const double memoryUsageMax = config_->memoryUsage();

      if (memoryUsage > memoryUsageMax)
        warn.append(QStringLiteral("%1: Memory usage WARN: %2 (max %3)\n").arg(client).arg(memoryUsage).arg(memoryUsageMax));
  }
}
