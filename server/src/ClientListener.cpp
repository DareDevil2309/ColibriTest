#include "ClientListener.h"
#include "ClientRegistry.h"
#include "Client.h"
#include "Protocol.h"

ClientListener::ClientListener(ClientRegistry* const registry, QObject* parent) :
QObject(parent),
registry_(registry) {
  connect(registry_, &ClientRegistry::clientAdded, this, [this] (Client* const client) {
    client->Ack();

    if (status_ == ListenerStatus::Run)
      client->Start();
  });
}

ClientListener::~ClientListener() {
}

void ClientListener::ToggleListen() {
  if (status_ == ListenerStatus::Run)
    ChangeStatus(ListenerStatus::Stop);
  else if (status_ == ListenerStatus::Stop)
    ChangeStatus(ListenerStatus::Run);
}

void ClientListener::ChangeStatus(ListenerStatus status)
{
  if (status_ != status) {
    status_ = status;
    
    if (status_ == ListenerStatus::Run)
      for (Client* const client : registry_->GetAll())
        client->Start();
    else if (status_ == ListenerStatus::Stop)
      for (Client* const client : registry_->GetAll())
        client->Stop();

    emit statusChanged(status_);
  }
}
