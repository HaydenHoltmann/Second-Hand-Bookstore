#ifndef BOOKMODEL_H
#define BOOKMODEL_H

#include <QObject>
#include <QStandardItem>
#include <QStandardItemModel>
//#include "database.h"
#include <vector>
#include <iostream>

class BookModel
{
public:
    void setModel(std::vector<std::vector<std::string>> database);
    static BookModel* getInstance();
    void setTestValue(std::string val);
    std::string getTestValue();

    BookModel(const BookModel&) = delete;
    BookModel& operator=(const BookModel&) = delete;

private:
    BookModel();
    static BookModel* model;
    std::string testValue;

};

#endif // BOOKMODEL_H
