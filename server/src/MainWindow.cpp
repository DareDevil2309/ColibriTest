#include "MainWindow.h"
#include "ui_mainwindow.h"
#include <QPushButton>
#include "ServerUiModel.h"

MainWindow::MainWindow(ServerUiModel* const server, QWidget *parent) :
QMainWindow(parent),
ui_(new Ui::MainWindow) {

  ui_->setupUi(this);
  connect(server, &ServerUiModel::clientConnected, this, [this] (const QString& Id, const QString& address, const QString& status)
  {
    int rowCount = ui_->clientsTable->rowCount();
    ui_->clientsTable->insertRow(rowCount);
    ui_->clientsTable->setItem(rowCount, 0, new QTableWidgetItem(Id));
    ui_->clientsTable->setItem(rowCount, 1, new QTableWidgetItem(address));
    ui_->clientsTable->setItem(rowCount, 2, new QTableWidgetItem(status));
  });

  connect(server, &ServerUiModel::clientStatusChanged, this, [this] (const QString& Id, const QString &status)
  {
    for (int i = 0; i < ui_->clientsTable->rowCount(); ++i) {
      if (ui_->clientsTable->item(i, 0)->text() == Id) {
        ui_->clientsTable->setItem(i, 2, new QTableWidgetItem(status));
        break;
      }
    }
  });

  connect(ui_->toggleClientsRunningButton, &QPushButton::clicked, server, &ServerUiModel::ToggleStartStop);

  connect(server, &ServerUiModel::clientListenerStatusChanged, this, [this] (const QString& text) {
    ui_->toggleClientsRunningButton->setText(text);
  });
}

MainWindow::~MainWindow()
{
  delete ui_;
}