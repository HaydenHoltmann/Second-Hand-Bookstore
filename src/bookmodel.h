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

private:
    BookModel();
    static BookModel* model;
    std::string testValue;
    QStandardItemModel* bookModel;

};

#endif // BOOKMODEL_H
