#include <QApplication>
#include "mainwindow.h"
//#include "database.h"
// #include "bookmodel.h"
// #include <iostream>
//#include "cartlog.h"
#include <string>
#include <vector>

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);

    MainWindow w;
    w.setWindowState(Qt::WindowMaximized);
    w.show();

    //CartLog log;

    //log.addLog(std::vector<std::vector<std::string>>());

    return a.exec();
    //return 0;
}
