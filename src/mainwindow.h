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

public slots:
  void testSlot();
  void cartProcess();

private:
  QGridLayout *layout;
  QPushButton *testButton;
  QTableView* table;
  QPushButton* addButton;
};
#endif // MAINWINDOW_H
