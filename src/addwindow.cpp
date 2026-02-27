#include "addwindow.h"
#include <QDebug>
#include <QLineEdit>
#include <QList>
#include <QSpinBox>
#include <QToolBar>
#include "inputlayout.h"

//TODO: When book is added, update the model

AddWindow::AddWindow(QWidget *parent)
    : QMainWindow{parent}
{
    //Widgets-------
    inputWidget = new InputLayout;

    inputWidget->setMinimumWidth(500);
    inputWidget->setMainButton(InputLayout::ADD);

    //This window-------
    this->setCentralWidget(inputWidget);

    connect(inputWidget, SIGNAL(recordAdded()), this, SLOT(addRecord()));
}

QStringList AddWindow::getRecord()
{
    return inputWidget->getRecord();
}

void AddWindow::addRecord()
{
    emit recordAdded();
}
