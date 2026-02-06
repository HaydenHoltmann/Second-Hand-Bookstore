#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  layout = new QGridLayout;
  testButton = new QPushButton("test");

  // layout->addWidget(testButton);

  this->setCentralWidget(testButton);
}

MainWindow::~MainWindow() {}
