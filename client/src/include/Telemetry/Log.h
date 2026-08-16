#pragma once
#include "Telemetry/ITelemetry.h"

namespace telemetry {
  class Log : public ITelemetry {
    public:
    QByteArray Generate() const override;
  };
}