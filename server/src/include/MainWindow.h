#pragma once
#include <QMainWindow>

class Server;

namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

private:
  Ui::MainWindow* ui_;
  Server* server_;

private slots:
  void AddClientToTable(quint64 Id, const QString& address, const QString& status);
  void RemoveClientFromTable(quint64 Id);
  void UpdateClientStatus(quint64 Id, const QString& status);
};