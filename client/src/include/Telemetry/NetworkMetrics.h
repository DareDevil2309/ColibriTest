#pragma once
#include "Telemetry/ITelemetry.h"

namespace telemetry {
  class NetworkMetrics : public ITelemetry {
    public:
    QByteArray Generate() const override;
  };
}