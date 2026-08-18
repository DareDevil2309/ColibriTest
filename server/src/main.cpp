#include <QApplication>
#include <QThread>
#include "Server.h"
#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    // Server logic runs off the GUI thread; UI talks via queued signals/slots.
    QThread* thread = new QThread();
    Server* server = new Server();
    server->moveToThread(thread);

    QObject::connect(thread, &QThread::started, server, &Server::Start);
    QObject::connect(thread, &QThread::finished, server, &Server::deleteLater);
    QObject::connect(thread, &QThread::finished, thread, &QThread::deleteLater);
    QObject::connect(&app, &QApplication::aboutToQuit, server, &Server::Stop);
    QObject::connect(&app, &QApplication::aboutToQuit, thread, &QThread::quit);

    thread->start();
    MainWindow mainWindow(server->GetUiModel());
    mainWindow.show();
    app.exec();
    thread->wait();
    return 0;
}