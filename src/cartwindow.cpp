#include "cartwindow.h"
#include <QTableView>
#include <QPushButton>
#include <QToolBar>
#include "cartmodel.h"
#include <QDebug>
#include <QMessageBox>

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

    //Signals and Slots-------
    connect(emptyCartButton, SIGNAL(clicked(bool)), this, SLOT(emptyTheCart()));

}

void CartWindow::updateTable()
{
    cartTable->setModel(model->getModel());
}

void CartWindow::emptyTheCart()
{
    emptyCartMessage = new QMessageBox(this);
    emptyCartMessage->setText("Are you sure you want to empty the cart?");
    emptyCartMessage->setStandardButtons(QMessageBox::Yes | QMessageBox::No);

    if(emptyCartMessage->exec() == QMessageBox::Yes)
    {
        qDebug() << "Cart has been emptied!";
        emit emptyPressed();
    }

}
