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

    //d1.removeRecord(2);
    std::vector<std::string> testIDs;

    testIDs.push_back("5");
    testIDs.push_back("14");
    testIDs.push_back("3");
    testIDs.push_back("22");
    testIDs.push_back("34");
    testIDs.push_back("1");

    d1.removeRecords(testIDs);

    //return a.exec();
    return 0;
}
