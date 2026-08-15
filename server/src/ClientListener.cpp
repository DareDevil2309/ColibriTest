#include "ClientListener.h"
#include "ClientRegistry.h"

ClientListener::ClientListener(ClientRegistry* const registry, QObject* parent) :
QObject(parent),
registry_(registry) {
  status_ = ListenerStatus::Stop;
}

ClientListener::~ClientListener() {
  StopListen();
}

void ClientListener::StartListen() {
  ChangeStatus(ListenerStatus::Running);
  ChangeStatus(ListenerStatus::Run);
}

void ClientListener::StopListen() {
  ChangeStatus(ListenerStatus::Stopping);
  ChangeStatus(ListenerStatus::Stop);
}

void ClientListener::ChangeStatus(ListenerStatus newStatus)
{
  if (newStatus != status_) {
    status_ = newStatus;
    emit statusChanged(status_);
  }
}
