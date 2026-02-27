#include "editwindow.h"
#include "inputlayout.h"

EditWindow::EditWindow(QWidget *parent)
    : QMainWindow{parent}
{
    inputWidget = new InputLayout;

    inputWidget->setMinimumWidth(500);
    inputWidget->setMainButton(InputLayout::EDIT);

    this->setCentralWidget(inputWidget);

    connect(inputWidget, SIGNAL(recordChanged()), this, SLOT(changeRecord()));
}

void EditWindow::setInputLayoutFields(QStringList input)
{
    inputWidget->setFields(input);
}

QStringList EditWindow::getRecord()
{
    return inputWidget->getRecord();
}

QString EditWindow::getBookID()
{
    return inputWidget->getBookID();
}

void EditWindow::changeRecord()
{
    emit recordChanged();
}
