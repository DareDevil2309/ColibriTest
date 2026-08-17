#pragma once
#include <QObject>

class ThresholdChecker : public QObject {
  Q_OBJECT
  
  public:
    ThresholdChecker(QObject* parent = nullptr);
    ThresholdChecker(const ThresholdChecker&) = delete;
    ThresholdChecker(ThresholdChecker&&) = delete;
    ThresholdChecker& operator=(const ThresholdChecker&) = delete;
    ThresholdChecker& operator=(ThresholdChecker&&) = delete;
    ~ThresholdChecker() = default;

    void Check();
};