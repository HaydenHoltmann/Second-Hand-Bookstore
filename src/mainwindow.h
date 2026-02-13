#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>

#include "cart.h"

class QGridLayout;
class QPushButton;
class QTableView;
class QLineEdit;
class QLabel;
class QSpinBox;
class BookModel;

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
  QPushButton* addToCartButton;
  Cart customerCart;

  QPushButton* cartButton;
  QPushButton* newBookButton;
  QPushButton* editButton;
  QLineEdit* searchEdit;

  QLabel* bookNoLabel;
  QLabel* cartAmountLabel;

  QSpinBox* itemQuantity;

  QList<QPushButton*> buttonList;

  int columns;
  int rows;

  BookModel* model;

};
#endif // MAINWINDOW_H
