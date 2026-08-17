#include "ThresholdConfigDialog.h"
#include "ui_thresholdconfigdialog.h"
#include "ThresholdConfig.h"

ThresholdConfigDialog::ThresholdConfigDialog(ThresholdConfig* const config, QWidget* parent) :
QDialog(parent),
ui_(new Ui::ThresholdConfigDialog),
config_(config) {
  ui_->setupUi(this);
  ui_->latencySpinBox->setValue(config->latency());
  ui_->packetLossSpinBox->setValue(config->packetLoss());
  ui_->cpuUsageSpinBox->setValue(config->cpuUsage());
  ui_->memoryUsageSpinBox->setValue(config->memoryUsage());
  ui_->bandwidthSpinBox->setValue(config->bandwidth());
  
  connect(ui_->buttonBox, &QDialogButtonBox::accepted, this, [this, config] () {
    config->ApplyAndSave(
      ui_->latencySpinBox->value(),
      ui_->packetLossSpinBox->value(),
      ui_->cpuUsageSpinBox->value(),
      ui_->memoryUsageSpinBox->value(),
      ui_->bandwidthSpinBox->value()
    );
  });
}

ThresholdConfigDialog::~ThresholdConfigDialog() {
  delete ui_;
}
