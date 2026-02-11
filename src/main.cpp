#include "mainwindow.h"
#include <QApplication>
//#include "database.h"
//#include "bookmodel.h"
//#include <iostream>

int main(int argc, char* argv[])
{
    //Database d1;
    //BookModel* b1 = BookModel::getInstance();

    //b1->setModel(d1.getColumns(), d1.getDatabase());

    //d1.getDatabase();
    //d1.outputDatabase();

    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
    //return 0;
}
