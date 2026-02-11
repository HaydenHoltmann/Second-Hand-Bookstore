#include "bookmodel.h"

BookModel* BookModel::model = nullptr;

BookModel::BookModel()
{
}

void BookModel::setModel(std::vector<std::vector<std::string> > database)
{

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

