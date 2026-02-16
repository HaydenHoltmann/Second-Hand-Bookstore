#include "cartwindow.h"
#include <QTableView>
#include <QPushButton>
#include <QToolBar>
#include "cartmodel.h"

CartWindow::CartWindow(QWidget* parent) : QMainWindow(parent)
{
    //Variables-------
    cartTable = new QTableView;

    //When pressed, confirm purchase
    buyButton = new QPushButton("Buy");

    //When pressed, confirm empty
    emptyCartButton = new QPushButton("Empty Cart");

    QToolBar* bottomBar = new QToolBar;

    bottomBar->addWidget(emptyCartButton);
    bottomBar->addWidget(buyButton);

    bottomBar->setMovable(false);


    model = CartModel::getInstance();

    cartTable->setModel(model->getModel());


    //Window-------
    this->setCentralWidget(cartTable);
    this->addToolBar(Qt::BottomToolBarArea, bottomBar);
}

void CartWindow::setData(std::vector<std::string> columns, std::vector<std::vector<std::string>> database)
{
    model->setModel(columns, database);
}
