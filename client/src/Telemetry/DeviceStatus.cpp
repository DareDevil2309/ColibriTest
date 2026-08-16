#include "Telemetry/DeviceStatus.h"
#include <QRandomGenerator>
#include <QElapsedTimer>
#include "Protocol.h"

telemetry::DeviceStatus::DeviceStatus(QElapsedTimer* const uptimeTimer) :
uptimeTimer_(uptimeTimer) {
    
}

QByteArray telemetry::DeviceStatus::Generate() const
{
    const double uptime = uptimeTimer_->elapsed() / 1000.0;
    QRandomGenerator* random = QRandomGenerator::global();
    const double cpuUsage = random->generateDouble() * 100.0;
    const double memoryUsage = random->generateDouble() * 100.0;
    return protocol::MakeDeviceStatus(uptime, cpuUsage, memoryUsage);
}