#include "Telemetry/NetworkMetrics.h"
#include <QRandomGenerator>
#include "Protocol.h"

QByteArray telemetry::NetworkMetrics::Generate() const
{
    QRandomGenerator* random = QRandomGenerator::global();
    const double bandwidth = 1.0 + random->generateDouble() * 999.0;
    const double latency = 1.0 + random->generateDouble() * 199.0;
    const double packetLoss = random->generateDouble() * 0.05;
    return protocol::MakeNetworkMetrics(bandwidth, latency, packetLoss);
}