#pragma once
#include <QMainWindow>

class ServerUiModel;

namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  MainWindow(ServerUiModel* const serverUiModel, QWidget *parent = nullptr);
  MainWindow(const MainWindow&) = delete;
  MainWindow(MainWindow&&) = delete;
  MainWindow& operator=(const MainWindow&) = delete;
  MainWindow& operator=(MainWindow&&) = delete;
  ~MainWindow();

private:
  Ui::MainWindow* ui_;
};