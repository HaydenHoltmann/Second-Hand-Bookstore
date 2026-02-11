#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QGridLayout;
class QPushButton;
class QTableView;

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

private:
  QGridLayout *layout;
  QPushButton *testButton;
  QTableView* table;
};
#endif // MAINWINDOW_H
