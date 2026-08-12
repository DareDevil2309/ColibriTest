#include <QCoreApplication>
#include <QTimer>
#include "DeviceClient.h"

int main(int argc, char* argv[]) {
  QCoreApplication app(argc, argv);
  QCoreApplication::setApplicationName(QStringLiteral("Colibri Client"));
  DeviceClient client;

  QTimer::singleShot(0, &client, &DeviceClient::start);

  return app.exec();
}