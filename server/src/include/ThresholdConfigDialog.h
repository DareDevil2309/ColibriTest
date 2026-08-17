#pragma once
#include <QDialog>

namespace Ui {class ThresholdConfigDialog;}
class ThresholdConfig;

class ThresholdConfigDialog : public QDialog {
  Q_OBJECT

  public:
    ThresholdConfigDialog(ThresholdConfig* const config, QWidget* parent = nullptr);
    ThresholdConfigDialog(const ThresholdConfigDialog&) = delete;
    ThresholdConfigDialog(ThresholdConfigDialog&&) = delete;
    ThresholdConfigDialog& operator=(const ThresholdConfigDialog&) = delete;
    ThresholdConfigDialog& operator=(ThresholdConfigDialog&&) = delete;
    ~ThresholdConfigDialog();

  private:
    Ui::ThresholdConfigDialog* ui_;
    ThresholdConfig* config_;
};