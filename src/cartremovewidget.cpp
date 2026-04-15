#include "cartremovewidget.h"
#include <QDebug>
#include <QHBoxLayout>
#include <QPushButton>
#include <QSpinBox>

CartRemoveWidget::CartRemoveWidget(QWidget* parent)
    : QWidget { parent }
{

    removeButton = new QPushButton("-");
    quantityBox = new QSpinBox;

    layout = new QHBoxLayout;

    pressed = false;

    layout->addWidget(removeButton);
    layout->addWidget(quantityBox);

    // quantityBox->setMinimum(0);
    quantityBox->hide();
    quantityBox->setValue(0);

    this->setLayout(layout);

    connect(removeButton, SIGNAL(clicked(bool)), this, SLOT(remove()));
    connect(quantityBox, SIGNAL(textChanged(QString)), this, SLOT(hideSpinBox(QString)));
}

void CartRemoveWidget::setSpinMax(int max)
{
    quantityBox->setMaximum(max);
}

void CartRemoveWidget::setSpinMin(int min)
{
    quantityBox->setMinimum(min);
}

void CartRemoveWidget::setButtonMaxSize(int width, int height)
{
    removeButton->setMaximumSize(width, height);
}

QPushButton* CartRemoveWidget::getButton()
{
    return removeButton;
}

QSpinBox* CartRemoveWidget::getSpinBox()
{
    return quantityBox;
}

void CartRemoveWidget::setSpinZero()
{
    quantityBox->setValue(0);
}

void CartRemoveWidget::test()
{
    /*qDebug() << "The button was pressed from inside of the widget";

    QPushButton* senderButton = qobject_cast<QPushButton*>(sender());
    QObject* widget = sender()->parent();
    qDebug() << "Number: " << this->accessibleName();
    if(senderButton)
    {
      senderButton->setText("This button was pressed");
        qDebug() << senderButton->accessibleName();
    }*/
}

void CartRemoveWidget::remove()
{
    // Spinbox value must be same as the cart quantity, and the cart quantity must decrease when removing a book
    int quantity = quantityBox->value();

    quantityBox->setValue(quantity - 1);
    quantityBox->show();
    // pressed = true;
}

void CartRemoveWidget::hideSpinBox(QString value)
{
    // If value is 0 remove from cart
    if (value == "0")
    {
        quantityBox->hide();
    }
}

void CartRemoveWidget::resetSpinBox()
{
    delete quantityBox;
    quantityBox = nullptr;
    quantityBox = new QSpinBox;

    quantityBox->hide();
}
