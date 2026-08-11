#include <QTcpServer>
#include <QTcpSocket>
#include "ClientRegistry.h"
#include "ClientConnectionListener.h"

ClientRegistry::ClientRegistry(ClientConnectionListener* listener, QObject *parent)
:
QObject(parent)
{
    connect(listener, &ClientConnectionListener::clientConnected, this, &ClientRegistry::OnClientConnected);
    connect(listener, &ClientConnectionListener::clientDisconnected, this, &ClientRegistry::OnClientDisconnected);
}

void ClientRegistry::OnClientConnected(QTcpSocket* socket) {
    clients_[++next_client_id_] = socket;
}

void ClientRegistry::OnClientDisconnected(QTcpSocket* socket)
{
    const quint64 id = clients_.key(socket);

    if (id != 0) {
        clients_.remove(id);
        socket->deleteLater();
    }
}