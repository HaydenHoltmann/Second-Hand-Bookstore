#include "cartwindow.h"
#include <QTableView>
#include <QPushButton>
#include <QToolBar>
#include "cartmodel.h"
#include <QDebug>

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
    this->setWindowTitle("Cart");

}

void CartWindow::updateTable()
{
    cartTable->setModel(model->getModel());
    //qDebug() << "Update Table slot was run";

}
