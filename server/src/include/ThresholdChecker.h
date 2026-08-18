#pragma once
#include <QObject>

class ThresholdConfig;
class QString;
class QJsonObject;

// Compares NetworkMetrics / DeviceStatus against ThresholdConfig; fills warn text.
class ThresholdChecker : public QObject {
  Q_OBJECT
  
  public:
    ThresholdChecker(ThresholdConfig* const config, QObject* parent = nullptr);
    ThresholdChecker(const ThresholdChecker&) = delete;
    ThresholdChecker(ThresholdChecker&&) = delete;
    ThresholdChecker& operator=(const ThresholdChecker&) = delete;
    ThresholdChecker& operator=(ThresholdChecker&&) = delete;
    ~ThresholdChecker() = default;

    void Check(const QString& type, const QJsonObject& data, QString& warn);

  private:
    ThresholdConfig* config_;
};