#include <QTcpServer>
#include <QTcpSocket>
#include "Client.h"
#include "ClientRegistry.h"
#include "ConnectionListener.h"

ClientRegistry::ClientRegistry(ConnectionListener* listener, QObject *parent)
:
QObject(parent)
{
    connect(listener, &ConnectionListener::socketConnected, this, &ClientRegistry::AddClient);
}

void ClientRegistry::AddClient(QTcpSocket* socket) {
    quint64 id = ++next_client_id_;
    Client* client = new Client(id, socket, this);
    connect(client, &Client::disconnected, this, &ClientRegistry::OnClientDisconnected);
    clients_[id] = client;
    emit clientAdded(client);
}

void ClientRegistry::OnClientDisconnected(quint64 id)
{
    // Drop from registry; UI row may remain as Disconnected via statusChanged.
    if (id != 0) {
        clients_[id]->deleteLater();
        clients_.remove(id);
        emit clientRemoved(id);
    }
}