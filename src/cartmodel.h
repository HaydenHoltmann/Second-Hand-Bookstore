#ifndef CARTMODEL_H
#define CARTMODEL_H

#include <vector>
#include <QStandardItemModel>

class CartModel
{
public:
    void setModel(std::vector<std::string> columnNames, std::vector<std::vector<std::string>> cartItems);
    QStandardItemModel* getModel();
    static CartModel* getInstance();
    void clearModel();

    CartModel(const CartModel&) = delete;
    CartModel& operator=(const CartModel&) = delete;

    //Delete if not used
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
    CartModel();
    static CartModel* model;
    QStandardItemModel* cartModel;
    int columns;
    int rows;
};

#endif // CARTMODEL_H
