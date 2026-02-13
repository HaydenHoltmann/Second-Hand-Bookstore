#include "mainwindow.h"
#include <QTableView>
#include "bookmodel.h"
#include <QGridLayout>
#include <QPushButton>
#include "database.h"
#include <QModelIndex>
#include <QDebug>
#include <QFile>
#include <QIcon>
#include <QLineEdit>
#include <QToolBar>
#include <QLabel>
#include <QStatusBar>
#include <QHeaderView>
#include <QSpinBox>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
//Widgets
  table = new QTableView();

  QIcon icon("Icons/cart.svg");

  //TODO: Add tooltips to things

  cartButton = new QPushButton(icon, "Cart");
  newBookButton = new QPushButton("Add");
  editButton = new QPushButton("Edit");
  searchEdit = new QLineEdit();
  searchEdit->setPlaceholderText("Search");

  bookNoLabel = new QLabel;
  cartAmountLabel = new QLabel;

  QWidget* spacer = new QWidget;

  itemQuantity = new QSpinBox;


//ToolBars
  QToolBar* sideBar = new QToolBar;
  QToolBar* topBar = new QToolBar;

  sideBar->addWidget(newBookButton);
  sideBar->addWidget(editButton);
  sideBar->setMovable(false);

  topBar->addWidget(searchEdit);
  topBar->addWidget(cartButton);
  topBar->setMovable(false);

//Status bar
  QStatusBar* status = new QStatusBar;

  status->addWidget(bookNoLabel);
  status->addWidget(spacer);
  status->addWidget(cartAmountLabel);


//TableView
  QFile style("stylesheets.qss");
  if(style.open(QIODevice::ReadOnly))
  {
      QString styleSheet = QLatin1String(style.readAll());
      this->setStyleSheet(styleSheet);
  }
  else
  {
      std::cout << "File failed to open." << std::endl;
  }

  Database db;
  model = BookModel::getInstance();

  model->setModel(db.getColumns(), db.getDatabase());

  table->setModel(model->getModel());
  table->setAccessibleName("Table View");

  //Can't edit data directy in the table
  table->setEditTriggers(QTableView::NoEditTriggers);

  rows = model->getRows();
  columns = model->getColumns();

  //Set amount of books
  bookNoLabel->setText(QString("Total Books: %0").arg(QString::number(rows)));



  for(int i = 0; i < rows; i++)
  {
      QStandardItem* newItem = model->getModel()->item(i, columns);

     //Returns the model index of the standard item
      QModelIndex modelIndex = newItem->index();

      addToCartButton = new QPushButton("+");
      addToCartButton->setStyleSheet("background-color: red");
      addToCartButton->setAccessibleName(QString::number(i));

     //Adds a widget in the cell of the model index
      addToCartButton->setMaximumSize(40, 40);
      table->setIndexWidget(modelIndex, addToCartButton);

      //Add button to list
      buttonList.append(addToCartButton);

      //TODO: If name too long to fit column, add tooltip that shows full name when hovering over the cell


     /*
      * Click button
      * Indicate that button has been clicked(change of colour etc.)
      * Use slot to add book to cart(and remove from cart if button pressed again)
      * Once in checkout, if checkout button is pressed, then selected items need to be removed from model and database(probably through a delegate)
      * What info carries on to cart? Copy the name, the isbn, all the data, what shows up in the cart, what gets added to the sale log, and what is needed to change the data
      */
      //connect(addToCartButton, SIGNAL(clicked(bool)), this, SLOT(cartProcess()));
  }

//TODO: Set cart amount. For now putting it at 0.00, but it could be left off at something else
  double total = 0.20;
  cartAmountLabel->setText(QString("Cart Total: %0").arg(QString::number(total, 'G', 6)));

  table->resizeRowsToContents();
  table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

  spacer->setMinimumSize(table->size().width(), 10);

//Window
  this->addToolBar(Qt::RightToolBarArea, sideBar);
  this->addToolBar(Qt::TopToolBarArea, topBar);

  this->setStatusBar(status);

  this->setCentralWidget(table);
  //this->adjustSize();
  this->resize(table->size());

  //Connect all the buttons to slots
  for(int i = 0; i < buttonList.size(); i++)
  {
      connect(buttonList.at(i), SIGNAL(clicked(bool)), this, SLOT(cartProcess()));
  }
}

MainWindow::~MainWindow() {}

void MainWindow::testSlot()
{
    qDebug() << "This button works";
    buttonList.at(0)->setStyleSheet("QPushButton {background-color: white}");
}

void MainWindow::cartProcess()
{
    qDebug() << "Add to Cart button was pressed.";
    int recordNo = 0;

    //Get button that was pressed
    QPushButton* senderButton = qobject_cast<QPushButton*>(sender());
    if(senderButton)
    {
      senderButton->setText("This button was pressed");
      recordNo = senderButton->accessibleName().toInt();
    }

    //Add QSpinBox with quantity of items

    //Quantity cannot be greater than how much stock there is
    QStandardItem* newItem = model->getModel()->item(recordNo, columns);

    //Returns the model index of the standard item
    QModelIndex modelIndex = newItem->index();

    itemQuantity = new QSpinBox;

    //Get quantity value for spinbox
    QStandardItem* quantItem = model->getModel()->item(recordNo, BookModel::QUANTITY);
    QModelIndex quantIndex = quantItem->index();

    int quantValue = quantIndex.data().toInt();

    itemQuantity->setMaximum(quantValue);
    itemQuantity->setMinimum(1);

    //TODO: If 0 remove from cart

    table->setIndexWidget(modelIndex, itemQuantity);

    //TODO: Update cartAmountLabel to show value of current cart

}
