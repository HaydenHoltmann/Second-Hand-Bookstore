#include "cartwindow.h"
#include <QTableView>
#include <QPushButton>
#include <QToolBar>
#include "cartmodel.h"
#include <QDebug>
#include <QMessageBox>
#include <QLabel>
#include "bookdelegate.h"

CartWindow::CartWindow(QWidget* parent) : QMainWindow(parent)
{
    //Variables-------
    cartTable = new QTableView;

    //When pressed, confirm purchase
    buyButton = new QPushButton("Buy");

    //When pressed, confirm empty
    emptyCartButton = new QPushButton("Empty Cart");

    cartTotalLabel = new QLabel(QString("Cart Total: R%0").arg(QString::number(0.00, 'f', 2)));

    QToolBar* bottomBar = new QToolBar;

    bottomBar->addWidget(emptyCartButton);
    bottomBar->addWidget(buyButton);
    bottomBar->addWidget(cartTotalLabel);

    bottomBar->setMovable(false);


    model = CartModel::getInstance();

    cartTable->setModel(model->getModel());



    //Window-------
    this->setCentralWidget(cartTable);
    this->addToolBar(Qt::BottomToolBarArea, bottomBar);
    this->setWindowTitle("Cart");

    //Signals and Slots-------
    connect(emptyCartButton, SIGNAL(clicked(bool)), this, SLOT(emptyTheCart()));
    connect(buyButton, SIGNAL(clicked(bool)), this, SLOT(processPurchase()));

}

void CartWindow::updateTotal(double total)
{
    cartTotalLabel->setText(QString("Cart Total: R%0").arg(QString::number(total, 'f', 2)));
}

void CartWindow::updateTable()
{
    cartTable->setModel(model->getModel());
}

void CartWindow::emptyTheCart()
{
    QMessageBox* emptyCartMessage = new QMessageBox(this);
    emptyCartMessage->setText("Are you sure you want to empty the cart?");
    emptyCartMessage->setStandardButtons(QMessageBox::Yes | QMessageBox::No);

    if(emptyCartMessage->exec() == QMessageBox::Yes)
    {
        qDebug() << "Cart has been emptied!";
        emit emptyPressed();
    }

}

void CartWindow::processPurchase()
{
    // Test
    // QPushButton* senderButton = qobject_cast<QPushButton*>(sender());

    qDebug() << "processPurchase() in CartWindow is running ...";
    // qDebug() << "Sender Button in processPurchase() CartWindow: " << senderButton->accessibleName();
    //   Test

    QMessageBox* buyCartMessage = new QMessageBox(this);
    buyCartMessage->setText("Are you sure you want to make this purchase?");
    buyCartMessage->setStandardButtons(QMessageBox::Yes | QMessageBox::No);

    if(buyCartMessage->exec() == QMessageBox::Yes)
    {
      emit purchased();
    }
}
