#pragma once
#include "Telemetry/ITelemetry.h"

class QElapsedTimer;

namespace telemetry {
  class DeviceStatus : public ITelemetry {
    public:
    DeviceStatus(QElapsedTimer* constuptimeTimer);
    QByteArray Generate() const override;

    private:
    QElapsedTimer* uptimeTimer_;
  };
}