#ifndef BOOKMODEL_H
#define BOOKMODEL_H

#include <QObject>
#include <QStandardItemModel>
#include <QStringList>
#include <vector>

class QStandardItem;

class BookModel
{
public:
    void setModel(std::vector<std::string> columnNames, std::vector<std::vector<std::string>> database);
    QStandardItemModel* getModel();
    static BookModel* getInstance();
    void setTestValue(std::string val);
    std::string getTestValue();
    void addRecord(QStringList record);

    BookModel(const BookModel&) = delete;
    BookModel& operator=(const BookModel&) = delete;

    enum columnNo{
        ID = 0,
        NAME = 1,
        AUTHOR = 2,
        DATE = 3,
        PUBLISHER = 4,
        GENRE = 5,
        ISBN = 6,
        ISBN13 = 7,
        PRICE = 8,
        QUANTITY = 9,
        CONDITION = 10,
        CART_BUTTON = 11,
    };

    int getColumns();
    int getRows();
private:
    BookModel();
    static BookModel* model;
    std::string testValue;
    QStandardItemModel* bookModel;
    int columns;
    int rows;

};

#endif // BOOKMODEL_H
