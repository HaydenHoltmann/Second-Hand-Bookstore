#include "mainwindow.h"
#include <QTableView>
#include "bookmodel.h"
#include <QGridLayout>
#include <QPushButton>
#include "database.h"
#include <QModelIndex>
#include <QDebug>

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

  //TODO: Add a checkbox or radio button for every entry
  int rows = model->getRows();
  int columns = model->getColumns();


  for(int i = 0; i < rows; i++)
  {
      QStandardItem* newItem = model->getModel()->item(i, columns);

     //Returns the model index of the standard item
      QModelIndex modelIndex = newItem->index();

      addButton = new QPushButton("+");
      addButton->setStyleSheet("background-color: red");

     //Adds a widget in the cell of the model index
      addButton->setMaximumSize(40, 40);
     table->setIndexWidget(modelIndex, addButton);


     /*
      * Click button
      * Indicate that button has been clicked(change of colour etc.)
      * Use slot to add book to cart(and remove from cart if button pressed again)
      * Once in checkout, if checkout button is pressed, then selected items need to be removed from model and database(probably through a delegate)
      * What info carries on to cart? Copy the name, the isbn, all the data, what shows up in the cart, what gets added to the sale log, and what is needed to change the data
      */
      connect(addButton, SIGNAL(clicked(bool)), this, SLOT(testSlot()));
  }


  this->setCentralWidget(table);
  //this->adjustSize();
  this->resize(table->size());
}

MainWindow::~MainWindow() {}

void MainWindow::testSlot()
{
    qDebug() << "This button works";
}

void MainWindow::cartProcess()
{

}
