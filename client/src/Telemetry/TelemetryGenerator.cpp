#include "Telemetry/TelemetryGenerator.h"
#include <QTimer>
#include <QElapsedTimer>
#include <QRandomGenerator>
#include "Telemetry/ITelemetry.h"
#include "Telemetry/NetworkMetrics.h"
#include "Telemetry/DeviceStatus.h"
#include "Telemetry/Log.h"
#include "Telemetry/TelemetryGenerator.h"

telemetry::TelemetryGenerator::TelemetryGenerator(QObject *parent) :
QObject(parent) {
  
  random_ = new QRandomGenerator();
  sendTimer_ = new QTimer(this);
  uptimeTimer_ = new QElapsedTimer();
  sendTimer_->setSingleShot(true);
  telemetries_.push_back(new telemetry::NetworkMetrics());
  telemetries_.push_back(new telemetry::DeviceStatus(uptimeTimer_));
  telemetries_.push_back(new telemetry::Log());
  connect(sendTimer_, &QTimer::timeout, this, &telemetry::TelemetryGenerator::onSendTimerFinished);
}

telemetry::TelemetryGenerator::~TelemetryGenerator() {
  for (telemetry::ITelemetry* const telemetry : telemetries_)
    delete telemetry;
  
  telemetries_.clear();
  
  if (random_) {
    delete random_;
    random_ = nullptr;
  }

  if (uptimeTimer_) {
    delete uptimeTimer_;
    uptimeTimer_ = nullptr;
  }
}

void telemetry::TelemetryGenerator::Start()
{
  if (sendTimer_->isActive())
    return;

  isStarted_ = true;
  uptimeTimer_->restart();
  restart();
}

void telemetry::TelemetryGenerator::Stop() {
  isStarted_ = false;
  sendTimer_->stop();
}

void telemetry::TelemetryGenerator::restart() {
  sendTimer_->start(random_->bounded(10, 101));
}

void telemetry::TelemetryGenerator::Generate() {
  int telemetriesSize = telemetries_.size();
  int telemetryRandomIndex = random_->bounded(0, telemetriesSize);
  QByteArray data = telemetries_[telemetryRandomIndex]->Generate();
  emit generated(data);
}

void telemetry::TelemetryGenerator::onSendTimerFinished() {
  Generate();
  
  if (isStarted_)
    restart();
}