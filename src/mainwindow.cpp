#include "mainwindow.h"
#include <QTableView>
#include "bookmodel.h"
#include <QGridLayout>
#include <QPushButton>
#include "database.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  layout = new QGridLayout;
  testButton = new QPushButton("test");
  table = new QTableView();

  Database db;
  BookModel* model = BookModel::getInstance();

  model->setModel(db.getColumns(), db.getDatabase());

  table->setModel(model->getModel());

  //Can't edit data directy in the table
  table->setEditTriggers(QTableView::NoEditTriggers);

  this->setCentralWidget(table);
  //this->adjustSize();
  this->resize(table->size());
}

MainWindow::~MainWindow() {}
