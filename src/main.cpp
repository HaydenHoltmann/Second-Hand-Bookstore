//#include "mainwindow.h"
//#include <QApplication>
#include "database.h"
// #include "bookmodel.h"
// #include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[])
{
    //QApplication a(argc, argv);

    /*MainWindow w;
    w.setWindowState(Qt::WindowMaximized);
    w.show();*/

    Database d1;

    //d1.getDatabase();

    d1.removeRecord(2);


    //return a.exec();
    return 0;
}
