#ifndef CARTDELEGATE_H
#define CARTDELEGATE_H

#include <QObject>
#include <QStyledItemDelegate>

class CartModel;

class CartDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    static CartDelegate* getInstance();
    void setData(std::vector<std::string> columns, std::vector<std::vector<std::string>> database);

signals:
    void modelChanged();


private:
    CartDelegate();
    CartModel* model;
    static CartDelegate* delegate;
};

#endif // CARTDELEGATE_H
