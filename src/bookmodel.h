#ifndef BOOKMODEL_H
#define BOOKMODEL_H

#include <QObject>
#include <vector>
#include <QStandardItemModel>


class BookModel
{
public:
    void setModel(std::vector<std::string> columnNames, std::vector<std::vector<std::string>> database);
    QStandardItemModel* getModel();
    static BookModel* getInstance();
    void setTestValue(std::string val);
    std::string getTestValue();

    BookModel(const BookModel&) = delete;
    BookModel& operator=(const BookModel&) = delete;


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
