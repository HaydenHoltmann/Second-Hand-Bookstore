#include "bookmodel.h"
#include <iostream>

//Qt Classes
#include <QStandardItem>
#include <QString>
#include <QStringList>
#include <QDebug>

BookModel* BookModel::model = nullptr;

BookModel::BookModel()
{
}

void BookModel::setModel(std::vector<std::string> columnNames, std::vector<std::vector<std::string> > database)
{
    int columns = database.size();

    int rows = 0;

    //Checks that there are columns before accessing any elements of the vector. There will be no columns if there is no table
    if(columns > 0 && !database[0].empty())
    {
        rows = database[0].size();
    }

    bookModel = new QStandardItemModel(rows, columns);


    //TODO: Set column names for the headers
    QStringList columnList;

    for(int i = 0; i < columnNames.size(); i++)
    {
        QString name = QString::fromStdString(columnNames[i]);

        columnList.append(name);
    }

    /*//Header name check(output)
    for(int j = 0; j < columnList->size(); j++)
    {
        qDebug() << columnList->at(j);
    }*/

    bookModel->setHorizontalHeaderLabels(columnList);

    //TODO: Add records to the model
    for(int i = 0; i < columns; i++)
    {
        for(int j = 0; j < rows; j++)
        {
            std::cout << database[i][j] << std::endl;

            QString itemText = QString::fromStdString(database[i][j]);
            QStandardItem* dbItem = new QStandardItem(itemText);

            bookModel->setItem(j, i, dbItem);

        }
    }

}

QStandardItemModel *BookModel::getModel()
{
    return bookModel;
}


BookModel* BookModel::getInstance()
{
    if(model == nullptr)
    {
        model = new BookModel;
    }

    return model;
}

void BookModel::setTestValue(std::string val)
{
    testValue = val;
}

std::string BookModel::getTestValue()
{
    return testValue;
}

