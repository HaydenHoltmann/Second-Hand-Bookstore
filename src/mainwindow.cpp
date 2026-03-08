#include "mainwindow.h"
#include "addwindow.h"
#include "bookdelegate.h"
#include "bookmodel.h"
#include "cartaddwidget.h"
#include "cartdelegate.h"
#include "cartlog.h"
#include "cartwindow.h"
#include "editwindow.h"
#include "logwindow.h"
#include <QDebug>
#include <QFile>
#include <QGridLayout>
#include <QHeaderView>
#include <QIcon>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QModelIndex>
#include <QModelIndexList>
#include <QPushButton>
#include <QSpinBox>
#include <QStatusBar>
#include <QString>
#include <QStringList>
#include <QTableView>
#include <QToolBar>
#include <vector>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    //Widgets-------
    table = new QTableView();

    //Terminal
    //QIcon icon("Icons/cart.svg");
    //Qt Creator
    QIcon icon("../../Icons/cart.svg");

    //TODO: Add tooltips to things

    cartButton = new QPushButton(icon, "Cart");
    newBookButton = new QPushButton("Add");
    editButton = new QPushButton("Edit");
    removeButton = new QPushButton("Remove");
    salesLogButton = new QPushButton("View Log");
    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("Search");

    bookNoLabel = new QLabel;
    cartAmountLabel = new QLabel;

    QWidget* spacer = new QWidget;

    //Windows-------
    cartWin = new CartWindow(this);
    addWin = new AddWindow(this);
    editWin = new EditWindow(this);
    logWin = new LogWindow(this);

    //ToolBars-------
    QToolBar* sideBar = new QToolBar;
    QToolBar* topBar = new QToolBar;

    sideBar->addWidget(newBookButton);
    sideBar->addWidget(editButton);
    sideBar->addWidget(removeButton);
    sideBar->setMovable(false);

    topBar->addWidget(searchEdit);
    topBar->addWidget(cartButton);
    topBar->addWidget(salesLogButton);
    topBar->setMovable(false);

    //Status bar-------
    QStatusBar* status = new QStatusBar;

    status->addWidget(bookNoLabel);
    status->addWidget(spacer);
    status->addWidget(cartAmountLabel);

    bookDelegate = new BookDelegate;

    //TableView-------
    QFile style("stylesheets.qss");
    if (style.open(QIODevice::ReadOnly)) {
        QString styleSheet = QLatin1String(style.readAll());
        this->setStyleSheet(styleSheet);
    } else {
        std::cout << "File failed to open." << std::endl;
    }

    model = BookModel::getInstance();

    //Update here-------
    updateTable();

    table->setAccessibleName("Table View");

    //Can't edit data directy in the table
    table->setEditTriggers(QTableView::NoEditTriggers);


    //Buttons here-------

    double total = 0.00;
    cartAmountLabel->setText(QString("Cart Total: R%0").arg(QString::number(total, 'f', 2)));

    table->resizeRowsToContents();
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    spacer->setMinimumSize(table->size().width(), 10);

    //Filling cartDB with empty column vectors-------
    for (int i = 0; i < columns; i++) {
        cartDB.push_back(std::vector<std::string>());
    }

    //This Window-------
    this->addToolBar(Qt::RightToolBarArea, sideBar);
    this->addToolBar(Qt::TopToolBarArea, topBar);

    this->setStatusBar(status);

    this->setCentralWidget(table);
    this->resize(table->size());

    this->setWindowTitle("Book Store");

    this->setObjectName("Main Window");

    //Signals and Slots-------
    //Opens Cart
    connect(cartButton, SIGNAL(clicked(bool)), cartWin, SLOT(show()));

    connect(cartWin, SIGNAL(emptyPressed()), this, SLOT(emptyCart()));
    connect(cartWin, SIGNAL(purchased()), this, SLOT(makePurchase()));

    //Add Window
    connect(newBookButton, SIGNAL(clicked(bool)), addWin, SLOT(show()));
    connect(addWin, SIGNAL(recordAdded()), this, SLOT(addBook()));

    //Edit Window
    connect(editButton, SIGNAL(clicked(bool)), editWin, SLOT(show()));
    connect(editButton, SIGNAL(clicked(bool)), this, SLOT(setEditWinFields()));
    connect(editWin, SIGNAL(recordChanged()), this, SLOT(changeRecord()));

    // Remove Button
    connect(removeButton, SIGNAL(clicked(bool)), this, SLOT(removeRecord()));

    // Sales Log
    connect(salesLogButton, SIGNAL(clicked(bool)), logWin, SLOT(show()));
}

MainWindow::~MainWindow() {}

void MainWindow::deleteAddWidgets()
{
    for (int i = 0; i < addWidgets.size(); i++)
    {
        delete addWidgets[i];
    }

    addWidgets.clear();
    buttonList.clear();
}

void MainWindow::updateTable()
{
    db.clearDatabase();

    model->setModel(db.getColumns(), db.getDatabase());

    table->setModel(model->getModel());

    rows = model->getRows();
    columns = model->getColumns();

    // Delete old addWidgets
    deleteAddWidgets();

    // Adding buttons to view
    for (int i = 0; i < rows; i++) {
        QStandardItem* newItem = model->getModel()->item(i, columns);

        //Returns the model index of the standard item
        QModelIndex modelIndex = newItem->index();

        addWidget = new CartAddWidget;
        //addWidget->setStyleSheet("background-color: red");
        addWidgets.append(addWidget);

        addToCartButton = addWidget->getButton();
        addToCartButton->setAccessibleName(QString::number(i));
        addWidget->getSpinBox()->setAccessibleName(QString::number(i));

        //Adds a widget in the cell of the model index
        addWidget->setButtonMaxSize(40, 40);
        table->setIndexWidget(modelIndex, addWidget);

        // Add button to list
        buttonList.append(addToCartButton);

        // TODO: If name too long to fit column, add tooltip that shows full name when hovering over the cell
    }

    // Set buttons max
    for (int i = 0; i < buttonList.size(); i++)
    {
        connect(buttonList.at(i), SIGNAL(clicked(bool)), this, SLOT(cartProcess()));
    }

    // Connect spinboxes
    for (int j = 0; j < addWidgets.size(); j++)
    {
        connect(addWidgets.at(j)->getSpinBox(), SIGNAL(valueChanged(int)), this, SLOT(updateCart()));
    }

    // Set amount of books
    bookNoLabel->setText(QString("Total Books: %0").arg(QString::number(rows)));

    std::cout << "Add widgets size() in updateTable(): " << addWidgets.size() << std::endl;
}

void MainWindow::testSlot()
{
    qDebug() << "Test slot activated";
    QModelIndexList list = table->selectionModel()->selectedIndexes();

    qDebug() << "List size: " << list.size();

    for (int i = 0; i < list.size(); i++) {
        qDebug() << list[i].data().toString();
    }
}

void MainWindow::cartProcess()
{
    // cartProcess() doesn't update the cart. The add() slot in CartAddWidget updates the spinbox which calls this.updateCart()

    int recordNo = 0;

    //Get button that was pressed-------
    QPushButton* senderButton = qobject_cast<QPushButton*>(sender());
    //Get the row number of the button that was pressed
    if(senderButton)
    {
      recordNo = senderButton->accessibleName().toInt();
    }

    //For now leave itemQuantity as a member variable because we might need access to it in other functions
    itemQuantity = addWidgets.at(recordNo)->getSpinBox();

    //Get quantity value for spinbox
    QStandardItem* quantItem = model->getModel()->item(recordNo, BookModel::QUANTITY);
    QModelIndex quantIndex = quantItem->index();

    int quantValue = quantIndex.data().toInt();

    //Set spinbox max here, because here we have access to the quantity value in the model
    itemQuantity->setMaximum(quantValue);
}

void MainWindow::updateCart()
{
    //Makes changes to the model
    CartDelegate* cartDel = CartDelegate::getInstance();

    int recordNo = 0;

    //Get spinbox that was changed-------
    QSpinBox* senderBox = qobject_cast<QSpinBox*>(sender());

    if(senderBox)
    {
        recordNo = senderBox->accessibleName().toInt();
    }

    // Get header names from bookModel-------
    if (columnNames.size() < columns)
    {
        for (int i = 0; i < columns; i++)
        {
            columnNames.push_back(model->getModel()->horizontalHeaderItem(i)->text().toStdString());
        }
    }

    //If the item already exist, update the quantity, don't add it again-------
    bool repeat = false;

    QStandardItem* idItem = model->getModel()->item(recordNo, BookModel::ID);
    QModelIndex idIndex = idItem->index();

    // book_id for book at recordNo
    std::string recordBookID = idIndex.data().toString().toStdString();

    for(int k = 0; k < cartDB[BookModel::ID].size(); k++)
    {
        if(cartDB[BookModel::ID][k] == recordBookID)
        {
            cartDB[BookModel::QUANTITY][k] = senderBox->text().toStdString();
            repeat = true;
        }

    }

    //If quantity is 0, remove the record from the database-------
    if(senderBox->value() == 0)
    {
        //Get the index value from cartDB using book_id rather than using recordNo
        int indexNo = 0;

        for(int x = 0; x < cartDB[BookModel::ID].size(); x++)
        {
            if(cartDB[BookModel::ID][x] == recordBookID)
            {
                indexNo = x;
            }
        }

        std::cout << cartDB[0].size() << std::endl;
        //Remove record
        for(int l = 0; l < cartDB.size(); l++)
        {
            cartDB[l].erase(cartDB[l].begin() + indexNo);
        }

        qDebug() << QString("Record No. %0 was erased at index %1").arg(recordNo).arg(indexNo);
    }

    //Add records to vector-------
    if(repeat == false)
    {
        for(int j = 0; j < columns; j++)
        {
                QStandardItem* columnItem = model->getModel()->item(recordNo, j);
                QModelIndex columnIndex = columnItem->index();


                //We can use BookModel::QUANTITY because it refers to the correct column, and we are getting the data from BookModel
                if(j == BookModel::QUANTITY)
                {
                    cartDB[j].push_back(senderBox->text().toStdString());
                }
                else
                {
                    cartDB[j].push_back(columnIndex.data().toString().toStdString());
                }

        }
    }

    cartDel->setData(columnNames, cartDB);

    //Update cart cost-------
    double currentCost = 0.00;

    for(int y = 0; y < cartDB[BookModel::PRICE].size(); y++)
    {
        //qDebug() << "Price: " << cartDB[BookModel::PRICE][y];
        //qDebug() << "Quantity: " << cartDB[BookModel::QUANTITY][y];
        currentCost += (std::stod(cartDB[BookModel::PRICE][y])  * std::stod(cartDB[BookModel::QUANTITY][y]));
    }


    cartAmountLabel->setText(QString("Cart Total: R%0").arg(QString::number(currentCost, 'f', 2)));
    cartWin->updateTotal(currentCost);

    //qDebug() << "Cart updated";

    cartWin->updateTable();
}

void MainWindow::emptyCart()
{
    for(int i = 0; i < cartDB.size(); i++)
    {
        cartDB[i].clear();
    }

    //Update Cart-------
    //Can't call updateCart() without a spinbox widget
    CartDelegate* cartDel = CartDelegate::getInstance();

    cartDel->setData(columnNames, cartDB);
    cartWin->updateTable();

    //TODO: Set spinboxes to zero-------
    for(int j = 0; j < addWidgets.size(); j++)
    {
        QSpinBox* currentBox = addWidgets[j]->getSpinBox();

        if(currentBox->value() > 0)
        {
            //currentBox->setValue(0);
            qDebug() << addWidgets.size();
            /*delete addWidgets[j];

            addWidgets[j] = new CartAddWidget;
            QStandardItem* newItem = model->getModel()->item(j, columns);

             //Returns the model index of the standard item
            QModelIndex modelIndex = newItem->index();

            addToCartButton = addWidgets[j]->getButton();
            addToCartButton->setAccessibleName(QString::number(j));
            addWidget->getSpinBox()->setAccessibleName(QString::number(j));


             //Adds a widget in the cell of the model index
            addWidget->setButtonMaxSize(40, 40);
            table->setIndexWidget(modelIndex, addWidgets[j]);*/
        }
    }

    // TODO: Clear cart total
    cartWin->updateTotal(0);
    cartAmountLabel->setText(QString("Cart Total: R%0").arg(QString::number(0, 'f', 2)));
}

void MainWindow::makePurchase()
{
    // Create log
    CartLog log;

    log.addLog(cartDB);

    // TODO:If quanitity is > 1, updateRecord don't removeRecords

    // Get DB records
    std::vector<std::vector<std::string>> tempDB = db.getDatabase();
    // Get Quantity column
    std::vector<std::string> bookQuantities = tempDB[BookModel::QUANTITY];

    if (cartDB.size() > 0)
    {

        std::vector<std::string> removeList;

        for (int i = 0; i < cartDB[0].size(); i++)
        {
            //  This function relies on the bookID being 1 off numbers of the index. Should you change the book_id in the future to something else, change this function
            if (std::stoi(cartDB[BookModel::QUANTITY][i]) < std::stoi(bookQuantities[std::stoi(cartDB[0][i]) - 1]))
            {
                std::vector<std::string> record;
                // Update
                for (int j = 0; j < columns; j++)
                {

                    if (j != BookModel::ID)
                    {
                        if (j == BookModel::QUANTITY)
                        {
                            int quantity = std::stoi(tempDB[j][std::stoi(cartDB[0][i]) - 1]);
                            quantity--;

                            record.push_back(std::to_string(quantity));
                        }
                        else
                        {
                            record.push_back(tempDB[j][std::stoi(cartDB[0][i]) - 1]);
                        }
                    }
                }

                db.updateRecord(record[0], record);
            }
            else
            {
                removeList.push_back(cartDB[0][i]);
            }
        }

        // Remove records from database
        db.removeRecords(removeList);

        // Update model and view
        updateTable();

        //TODO: Clear the cart
        emptyCart();

        qDebug() << "Purchase Made!";
    }
}

void MainWindow::addBook()
{
    QStringList record = addWin->getRecord();

    std::vector<std::string> recordVector;

    for (int i = 0; i < record.size(); i++) {
        recordVector.push_back(record[i].toStdString());
    }

    int exit = db.addRecord(recordVector);

    if (exit == Database::OK) {
        QMessageBox* successfulBox = new QMessageBox(addWin);

        successfulBox->setText("The book was added successfully.");
        successfulBox->setStandardButtons(QMessageBox::Ok);

        successfulBox->show();

        //db.clearDatabase();(added to updateTable())

        //TODO: BUG: New buttons are adding small
        updateTable();
    } else {
        QMessageBox* problemBox = new QMessageBox(addWin);

        problemBox->setText("There was an issue adding the book (" + QString::number(exit) + ").");
        problemBox->setStandardButtons(QMessageBox::Ok);

        problemBox->show();
    }
}

void MainWindow::setEditWinFields()
{
    QModelIndexList list = table->selectionModel()->selectedIndexes();
    QStringList selected;

    for (int i = 0; i < list.size() - 1; i++) {
        selected.push_back(list[i].data().toString());
    }

    editWin->setInputLayoutFields(selected);
}

void MainWindow::changeRecord()
{
    QStringList record = editWin->getRecord();
    QString bookID = editWin->getBookID();

    std::vector<std::string> recordVector;

    for (int i = 0; i < record.size(); i++) {
        recordVector.push_back(record[i].toStdString());
    }

    int exit = db.updateRecord(bookID.toStdString(), recordVector);

    if (exit == Database::OK) {
        QMessageBox* successfulBox = new QMessageBox(editWin);

        successfulBox->setText("The book was update successfully.");
        successfulBox->setStandardButtons(QMessageBox::Ok);

        successfulBox->show();

        //update the model
        //db.clearDatabase();(added to updateTable())

        updateTable();
    } else {
        QMessageBox* problemBox = new QMessageBox(editWin);

        problemBox->setText("There was an issue updating the book record (" + QString::number(exit)
                            + ").");
        problemBox->setStandardButtons(QMessageBox::Ok);

        problemBox->show();
    }
}

void MainWindow::removeRecord()
{
    QModelIndexList list = table->selectionModel()->selectedIndexes();
    std::vector<std::string> removeList;

    // If quantity is > than 1 ask if you want to change quantity
    QMessageBox* sureBox = new QMessageBox(this);

    sureBox->setText("Are you sure you want to remove this book?");
    sureBox->setStandardButtons(QMessageBox::Yes | QMessageBox::No);

    if (sureBox->exec() == QMessageBox::Yes)
    {
        if (list.size() != 0) // Put this before the message box so if nothing is selected it will show a different message
        {
            removeList.push_back(list[0].data().toString().toStdString());
            db.removeRecords(removeList);
            updateTable();
        }
    }
}

