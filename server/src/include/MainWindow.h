#pragma once
#include <QMainWindow>

class ServerUiModel;

namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  MainWindow(ServerUiModel* const server, QWidget *parent = nullptr);
  ~MainWindow();

private:
  Ui::MainWindow* ui_;
};