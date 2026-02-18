#include "cartdelegate.h"
#include "cartmodel.h"
#include <iostream>

CartDelegate* CartDelegate::delegate = nullptr;

CartDelegate::CartDelegate()
{
    model = CartModel::getInstance();
}

CartDelegate* CartDelegate::getInstance()
{
    if(delegate == nullptr)
    {
        delegate = new CartDelegate;
    }

    return delegate;

}

void CartDelegate::setData(std::vector<std::string> columns, std::vector<std::vector<std::string> > database)
{
    model->setModel(columns, database);

    //std::cout<<"CartDelegate::setData() is run"<<std::endl;


}

