#include "logwindow.h"
#include <QAction>
#include <QDate>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileSystemModel>
#include <QLabel>
#include <QModelIndex>
#include <QPushButton>
#include <QScrollArea>
#include <QStackedWidget>
#include <QString>
#include <QToolBar>
#include <QTreeView>

LogWindow::LogWindow(
    QWidget* parent)
    : QMainWindow { parent }
{
    logLabel = new QLabel;
    model = new QFileSystemModel;
    tree = new QTreeView;

    backButton = new QPushButton("Back");

    stackWidget = new QStackedWidget;

    // ToolBars
    topBar = new QToolBar;
    topBar->setMovable(false);
    topBar->addWidget(backButton);

    this->addToolBar(Qt::TopToolBarArea, topBar);

    topBar->hide();

    months = { "January",
        "February",
        "March",
        "April",
        "May",
        "June",
        "July",
        "August",
        "September",
        "October",
        "November",
        "December" };

    // Get Path
    QString homePath = QString::fromStdString(std::getenv("HOME"));

    QString filePath = QString("%0/Book_Logs/").arg(homePath);

    // Set Model and View
    model->setRootPath(filePath);
    model->setFilter(QDir::Dirs | QDir::NoDotAndDotDot);

    tree->setModel(model);
    tree->setRootIndex(model->index(filePath));
    tree->setColumnHidden(1, true);
    tree->setColumnHidden(2, true);
    tree->setColumnHidden(3, true);

    scrollWidget = new QScrollArea;

    stackWidget->addWidget(tree);

    this->setCentralWidget(stackWidget);

    connect(tree, SIGNAL(doubleClicked(QModelIndex)), this, SLOT(setLog()));
}

void LogWindow::setLog()
{
    currentDir = model->filePath(tree->currentIndex());

    QFile logFile(currentDir + "/log.txt");

    if (!logFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "Failed to open log file.";
    }

    QString outputLog;

    while (!logFile.atEnd())
    {
        outputLog.append(logFile.readLine());
    }

    logLabel->setText(outputLog);

    scrollWidget->setWidget(logLabel);

    topBar->show();

    stackWidget->addWidget(scrollWidget);

    stackWidget->setCurrentIndex(1);

    connect(backButton, SIGNAL(clicked(bool)), this, SLOT(toTree()));
}

void LogWindow::toTree()
{
    topBar->hide();

    stackWidget->setCurrentIndex(0);
}
