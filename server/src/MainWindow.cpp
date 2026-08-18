#include "MainWindow.h"
#include "ui_mainwindow.h"
#include <QPushButton>
#include "ServerUiModel.h"
#include "ThresholdConfigDialog.h"

MainWindow::MainWindow(ServerUiModel* const serverUiModel, QWidget *parent) :
QMainWindow(parent),
ui_(new Ui::MainWindow) {

  ui_->setupUi(this);
  connect(serverUiModel, &ServerUiModel::clientConnected, this, [this] (const QString& Id, const QString& address, const QString& status)
  {
    int rowCount = ui_->clientsTable->rowCount();
    ui_->clientsTable->insertRow(rowCount);
    ui_->clientsTable->setItem(rowCount, 0, new QTableWidgetItem(Id));
    ui_->clientsTable->setItem(rowCount, 1, new QTableWidgetItem(address));
    ui_->clientsTable->setItem(rowCount, 2, new QTableWidgetItem(status));
  });

  connect(serverUiModel, &ServerUiModel::clientStatusChanged, this, [this] (const QString& Id, const QString &status)
  {
    for (int i = 0; i < ui_->clientsTable->rowCount(); ++i) {
      if (ui_->clientsTable->item(i, 0)->text() == Id) {
        ui_->clientsTable->setItem(i, 2, new QTableWidgetItem(status));
        break;
      }
    }
  });

  connect(ui_->toggleClientsRunningButton, &QPushButton::clicked, serverUiModel, &ServerUiModel::ToggleStartStop);

  connect(serverUiModel, &ServerUiModel::clientListenerStatusChanged, this, [this] (const QString& text) {
    ui_->toggleClientsRunningButton->setText(text);
  });

  connect(serverUiModel, &ServerUiModel::telemetryRowAdded, this, [this]
    (const QString& Id,
    const QString& time,
    const QString& type,
    const QString& data) {
      int rowCount = ui_->logsTable->rowCount();
      ui_->logsTable->insertRow(rowCount);
      ui_->logsTable->setItem(rowCount, 0, new QTableWidgetItem(Id));
      ui_->logsTable->setItem(rowCount, 1, new QTableWidgetItem(time));
      ui_->logsTable->setItem(rowCount, 2, new QTableWidgetItem(type));
      ui_->logsTable->setItem(rowCount, 3, new QTableWidgetItem(data));
  });

  // Dialog stays on the GUI thread (config access is mutex-protected).
  connect(ui_->actionTreshold, &QAction::triggered, this, [this, serverUiModel]() {
    ThresholdConfigDialog thresholdDialog(serverUiModel->config(), this);
    thresholdDialog.exec();
  });

  connect(serverUiModel, &ServerUiModel::logAdded, ui_->logsText, &QTextEdit::append);
}

MainWindow::~MainWindow()
{
  delete ui_;
}