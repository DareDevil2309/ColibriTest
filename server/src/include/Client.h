#pragma once
#include <QObject>
#include <QString>

class QTcpSocket;

enum class ClientStatus {
    Disconnected,
    Connected,
};

class Client : public QObject {
    Q_OBJECT

public:
    explicit Client(quint64 Id, QTcpSocket* const socket, QObject* parent = nullptr);
    Client(const Client&) = delete;
    Client(Client&&) = delete;
    Client& operator=(const Client&) = delete;
    Client& operator=(Client&&) = delete;
    ~Client() = default;

    void Disconnect();
    void Ack();
    void Start();
    void Stop();

    const quint64& GetId() const { return id_; }
    const ClientStatus& GetStatus() const { return status_; }
    QString GetAddress() const;

signals:
    void disconnected(quint64 id);
    void statusChanged(ClientStatus status);

private:
    quint64 id_ = 0;
    QTcpSocket* socket_ = nullptr;
    ClientStatus status_ = ClientStatus::Disconnected;

    private:
    void ChangeStatus(ClientStatus newStatus);
    void OnConnected();
};