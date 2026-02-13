#include "mainwindow.h"
#include <QApplication>
// #include "database.h"
// #include "bookmodel.h"
// #include <iostream>
#include "cart.h"
#include <string>
#include <vector>

int main(int argc, char* argv[])
{
    // Database d1;
    // BookModel* b1 = BookModel::getInstance();

    // b1->setModel(d1.getColumns(), d1.getDatabase());

    // d1.getDatabase();
    // d1.outputDatabase();

    QApplication a(argc, argv);
    //a.setStyleSheet("QPushButton {background-color: red}");

    MainWindow w;
    w.setWindowState(Qt::WindowMaximized);
    w.show();

    /*Cart newCart;
    std::vector<std::string> stuff;

    stuff.push_back("1, The Silent River, James Holloway, 2010-03-12, Northwind Press, Fiction', 0143123456, 9780143123456, 12.99, 1, good");
    stuff.push_back("2, Echoes of Iron, Lydia Marsh, 2015-07-08, Harbor Books, Fantasy, 0387123456, 9780387123456, 15.50, 2, good");
    stuff.push_back("3, A Brief Guide to Stars, Neil Carter, 2008-11-20, Cosmos House, Science, 0679123456, 9780679123456, 18.00, 1, great");
    stuff.push_back("4, The Last Orchard, Emily Rowe, 2012-09-01, Greenleaf, Literary, 0452123456, 9780452123456, 14.25, 1, good");
    stuff.push_back("5, Broken Compass, Aaron Pike, 2018-02-14, Trailmark, Thriller, 0312123456, 9780312123456, 16.99, 3, good");

    newCart.addToCart(stuff);*/

    return a.exec();
    //return 0;
}
