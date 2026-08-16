#pragma once
#include <QObject>

class QTcpSocket;

namespace telemetry {
  class TelemetryGenerator;
  
  class TelemetrySender : public QObject {
    Q_OBJECT
    
    public:
      TelemetrySender(TelemetryGenerator* const generator, QTcpSocket* const socket, QObject* parent = nullptr);
      TelemetrySender(const TelemetrySender&) = delete;
      TelemetrySender(TelemetrySender&&) = delete;
      TelemetrySender& operator=(const TelemetrySender&) = delete;
      TelemetrySender& operator=(TelemetrySender&&) = delete;
      ~TelemetrySender() = default;
  };
}