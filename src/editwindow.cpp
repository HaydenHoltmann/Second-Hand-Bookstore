#include "editwindow.h"
#include "inputlayout.h"

EditWindow::EditWindow(QWidget *parent)
    : QMainWindow{parent}
{
    inputWidget = new InputLayout;

    inputWidget->setMinimumWidth(500);
    inputWidget->setMainButton(InputLayout::EDIT);

    this->setCentralWidget(inputWidget);
}

void EditWindow::setInputLayoutFields(QStringList input)
{
    inputWidget->setFields(input);
}
