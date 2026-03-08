#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>
#include "database.h"

class QGridLayout;
class QPushButton;
class QTableView;
class QLineEdit;
class QLabel;
class QSpinBox;
class BookModel;
class CartAddWidget;
class BookDelegate;
class CartWindow;
class AddWindow;
class EditWindow;
class LogWindow;

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  MainWindow(QWidget *parent = nullptr);
  ~MainWindow();
  void deleteAddWidgets();

  public slots:
  void testSlot();
  void cartProcess();
  void updateCart();
  void emptyCart();
  void makePurchase();
  void addBook();
  void setEditWinFields();
  void changeRecord();
  void removeRecord();

  private:
  Database db;

  QGridLayout *layout;
  QPushButton *testButton;
  QTableView* table;
  QPushButton* addToCartButton;

  QPushButton* cartButton;
  QPushButton* newBookButton;
  QPushButton* editButton;
  QPushButton* removeButton;
  QPushButton* salesLogButton;
  QLineEdit* searchEdit;

  QLabel* bookNoLabel;
  QLabel* cartAmountLabel;

  QSpinBox* itemQuantity;

  QList<QPushButton*> buttonList;

  int columns;
  int rows;

  BookModel* model;
  CartAddWidget* addWidget;

  QList<CartAddWidget*> addWidgets;

  BookDelegate* bookDelegate;

  std::vector<std::string> columnNames;
  std::vector<std::vector<std::string>> cartDB;

  CartWindow* cartWin;
  AddWindow* addWin;
  EditWindow* editWin;
  LogWindow* logWin;

  void updateTable();
};
#endif // MAINWINDOW_H
