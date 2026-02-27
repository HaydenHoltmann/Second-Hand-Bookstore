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
    columns = 0;
    rows = 0;

    //So you don't get a segmentation fault if you don't use setModel();
    bookModel = nullptr;
}

void BookModel::setModel(std::vector<std::string> columnNames, std::vector<std::vector<std::string> > database)
{
    std::cout << "setModel() is running..." << std::endl;
    columns = database.size();

    //Checks that there are columns before accessing any elements of the vector. There will be no columns if there is no table
    //TODO: Check this with an empty database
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

    //Add Header for "add to cart"
    columnList.append(QString("Add To Cart"));

    /*//Header name check(output)
    for(int j = 0; j < columnList->size(); j++)
    {
        qDebug() << columnList->at(j);
    }*/

    bookModel->setHorizontalHeaderLabels(columnList);

    //Add records to the model
    for(int i = 0; i < columns; i++)
    {
        for(int j = 0; j < rows; j++)
        {
            QString itemText = QString::fromStdString(database[i][j]);
            QStandardItem* dbItem = new QStandardItem(itemText);

            bookModel->setItem(j, i, dbItem);

        }
    }

    //Add empty column to model for "add to cart"
    for(int k = 0; k < rows; k++)
    {
        QStandardItem* emptyItem = new QStandardItem();

        bookModel->setItem(k, columns, emptyItem);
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

int BookModel::getColumns()
{
    return columns;
}

int BookModel::getRows()
{
    return rows;
}

