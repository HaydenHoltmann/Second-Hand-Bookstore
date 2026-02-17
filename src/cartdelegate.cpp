#include "cartdelegate.h"
#include "cartmodel.h"
#include <iostream>

CartDelegate* CartDelegate::delegate = nullptr;

CartDelegate::CartDelegate()
{
    model = CartModel::getInstance();
}

CartModel *CartDelegate::getInstance()
{
    if(model == nullptr)
    {
        model = new CartDelegate;
    }

    return model;

}

void CartDelegate::setData(std::vector<std::string> columns, std::vector<std::vector<std::string> > database)
{
    model->setModel(columns, database);

    std::cout<<"CartDelegate::setData() is run"<<std::endl;


}
