#pragma once
#include <QByteArray>

namespace telemetry {
  class ITelemetry {
    public:
    ITelemetry() = default;
    ITelemetry(const ITelemetry&) = delete;
    ITelemetry(ITelemetry&&) = delete;
    ITelemetry operator=(const ITelemetry&) = delete;
    ITelemetry operator=(ITelemetry&&) = delete;
    virtual ~ITelemetry() = default;
    virtual QByteArray Generate() const = 0;
  };
}