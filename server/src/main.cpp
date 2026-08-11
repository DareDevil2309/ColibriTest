#include <QApplication>
#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    MainWindow mainWindow;
    mainWindow.setWindowTitle("Colibri Test");
    mainWindow.resize(1024, 720);
    mainWindow.show();
    app.exec();
    return 0;
}