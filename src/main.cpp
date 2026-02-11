// #include "mainwindow.h"
// #include <QApplication>
#include "database.h"
#include "bookmodel.h"
#include <iostream>

int main(int argc, char* argv[])
{
    Database d1;
    BookModel* b1 = BookModel::getInstance();

    b1->setTestValue("Test Value");
    std::cout << "B1: " << b1->getTestValue() << std::endl;

    BookModel* b2 = BookModel::getInstance();
    std::cout << "B2: " << b2->getTestValue() << std::endl;

    b2->setTestValue("Setting with b2");

    std::cout << "B1(again): " << b1->getTestValue() << std::endl;

    BookModel* b3 = BookModel::getInstance();
    std::cout << "B3: " << b3->getTestValue() << std::endl;


    //d1.getDatabase();
    //d1.outputDatabase();

    // QApplication a(argc, argv);
    // MainWindow w;
    // w.show();
    // return a.exec();
    return 0;
}
