#include "cartmodel.h"
#include <QStringList>
#include <QDebug>

CartModel* CartModel::model = nullptr;

CartModel::CartModel()
{
    columns = 0;
    rows = 0;
    //So you don't get a segmentation fault if you don't use setModel()
    cartModel = nullptr;
}

void CartModel::setModel(std::vector<std::string> columnNames, std::vector<std::vector<std::string> > cartItems)
{
    columns = cartItems.size();

    //Checks that there are columns.
    //TODO: Check this with an empty cartItems
    if(columns > 0 && !cartItems[0].empty())
    {
        rows = cartItems[0].size();
    }
    else
    {
        //Makes rows zero if the column is empty. rows exists the the life of the CartModel object, therefore everytime the function is called, if it was empty
        //it wouldn't update the rows value and cause a segmentation fault
        rows = 0;
    }

    cartModel = new QStandardItemModel(rows, columns);

    QStringList columnList;

    //Prep column names for model
    for(int i = 0; i < columnNames.size(); i++)
    {
        QString name = QString::fromStdString(columnNames[i]);

        columnList.append(name);
    }

    columnList.append(QString("Remove From Cart"));

    cartModel->setHorizontalHeaderLabels(columnList);

    for(int i = 0; i < columns; i++)
    {
        for(int j = 0; j < rows; j++)
        {
            QString itemText = QString::fromStdString(cartItems[i][j]);
            QStandardItem* cartItem = new QStandardItem(itemText);

            cartModel->setItem(j, i, cartItem);
        }
    }

    //Empty column for "Remove from cart"
    for(int k = 0; k < rows; k++)
    {
        QStandardItem* emptyItem = new QStandardItem;

        cartModel->setItem(k, columns, emptyItem);
    }

}

QStandardItemModel *CartModel::getModel()
{
    return cartModel;
}

//Instance of CartModel not our QStandardItemModel
CartModel *CartModel::getInstance()
{
    if(model == nullptr)
    {
        model = new CartModel;
    }

    return model;
}

void CartModel::clearModel()
{
    if (cartModel != nullptr)
    {
        cartModel->clear();
    }
}

int CartModel::getColumns()
{
    return columns;
}

int CartModel::getRows()
{
    return rows;
}
