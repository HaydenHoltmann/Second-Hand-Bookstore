//#include <QApplication>
//#include "mainwindow.h"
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

    //d1.removeRecords(testIDs);
    std::vector<std::string> record;

    record.push_back("Harry Potter");
    record.push_back("JK Rowling");
    record.push_back("2001-02-11");
    record.push_back("Penguin");
    record.push_back("Fantasy");
    record.push_back("77484797249");
    record.push_back("7248742749274747");
    record.push_back("20.00");
    record.push_back("1");
    record.push_back("great");

    d1.addRecord(record);

    //return a.exec();
    return 0;
}
