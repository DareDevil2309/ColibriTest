#include "Telemetry/TelemetrySender.h"
#include <QTcpSocket>
#include "Telemetry/TelemetryGenerator.h"

telemetry::TelemetrySender::TelemetrySender(TelemetryGenerator *const generator, QTcpSocket* const socket, QObject *parent) :
QObject(parent) {
  
  connect(generator, &TelemetryGenerator::generated, this, [this, socket] (const QByteArray& data) {
    socket->write(data);
  });
}
