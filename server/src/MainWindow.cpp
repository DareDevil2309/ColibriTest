#include "MainWindow.h"
#include "Server.h"

MainWindow::MainWindow(QWidget *parent)
  : QMainWindow(parent)
  , server_(new Server(this))
{
    server_->Start();
}

MainWindow::~MainWindow()
{
    if (server_)
        server_->Stop();
}
