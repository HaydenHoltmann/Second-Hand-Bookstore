#include "cartaddwidget.h"
#include <QPushButton>
#include <QSpinBox>
#include <QHBoxLayout>
#include <QDebug>

CartAddWidget::CartAddWidget(QWidget* parent)
    : QWidget { parent }
{

    addButton = new QPushButton("+");
    quantityBox = new QSpinBox;

    layout = new QHBoxLayout;

    pressed = false;

    layout->addWidget(addButton);
    layout->addWidget(quantityBox);

    //quantityBox->setMinimum(0);
    quantityBox->hide();
    quantityBox->setValue(0);


    this->setLayout(layout);


    connect(addButton, SIGNAL(clicked(bool)), this, SLOT(add()));
    connect(quantityBox, SIGNAL(textChanged(QString)), this, SLOT(hideSpinBox(QString)));
}



void CartAddWidget::setSpinMax(int max)
{
    quantityBox->setMaximum(max);
}

void CartAddWidget::setSpinMin(int min)
{
    quantityBox->setMinimum(min);
}

void CartAddWidget::setButtonMaxSize(int width, int height)
{
    addButton->setMaximumSize(width, height);
}

QPushButton *CartAddWidget::getButton()
{
    return addButton;
}

QSpinBox *CartAddWidget::getSpinBox()
{
    return quantityBox;
}

void CartAddWidget::setSpinZero()
{
    quantityBox->setValue(0);
}

void CartAddWidget::test()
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

void CartAddWidget::add()
{
    int quantity = quantityBox->value();

    quantityBox->setValue(quantity + 1);
    quantityBox->show();
    // pressed = true;
}

void CartAddWidget::hideSpinBox(QString value)
{
    if(value == "0")
    {
        quantityBox->hide();
    }
}

void CartAddWidget::resetSpinBox()
{
    delete quantityBox;
    quantityBox = nullptr;
    quantityBox = new QSpinBox;

    quantityBox->hide();
}

