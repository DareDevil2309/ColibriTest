#include <QApplication>
#include "Server.h"
#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    Server server;
    MainWindow mainWindow(server.GetUiModel());
    mainWindow.show();
    app.exec();
    return 0;
}