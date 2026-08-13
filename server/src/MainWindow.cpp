#include "MainWindow.h"
#include "Server.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
  : QMainWindow(parent)
  , server_(new Server(this)),
    ui_(new Ui::MainWindow)
{
    ui_->setupUi(this);
    server_->Start();
    connect(server_, &Server::clientConnected, this, &MainWindow::AddClientToTable);
    connect(server_, &Server::clientDisconnected, this, &MainWindow::RemoveClientFromTable);
    connect(server_, &Server::clientStatusChanged, this, &MainWindow::UpdateClientStatus);
}

MainWindow::~MainWindow()
{
    if (server_)
        server_->Stop();

    delete ui_;
}

void MainWindow::AddClientToTable(quint64 Id, const QString& address, const QString& status)
{
    ui_->clientsTable->insertRow(ui_->clientsTable->rowCount());
    ui_->clientsTable->setItem(ui_->clientsTable->rowCount() - 1, 0, new QTableWidgetItem(QString::number(Id)));
    ui_->clientsTable->setItem(ui_->clientsTable->rowCount() - 1, 1, new QTableWidgetItem(address));
    ui_->clientsTable->setItem(ui_->clientsTable->rowCount() - 1, 2, new QTableWidgetItem(status));
}

void MainWindow::RemoveClientFromTable(quint64 Id)
{
    for (int i = 0; i < ui_->clientsTable->rowCount(); ++i) {
        if (ui_->clientsTable->item(i, 0)->text().toULongLong() == Id) {
            ui_->clientsTable->removeRow(i);
            break;
        }
    }
}

void MainWindow::UpdateClientStatus(quint64 Id, const QString &status)
{
    for (int i = 0; i < ui_->clientsTable->rowCount(); ++i) {
        if (ui_->clientsTable->item(i, 0)->text().toULongLong() == Id) {
            ui_->clientsTable->setItem(i, 2, new QTableWidgetItem(status));
            break;
        }
    }
}
