#ifndef CARTWINDOW_H
#define CARTWINDOW_H

#include <QList>
#include <QMainWindow>
#include <vector>

class QTableView;
class QPushButton;
class CartModel;
class QLabel;
class BookDelegate;
class CartRemoveWidget;

class CartWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit CartWindow(QWidget* parent = nullptr);
    void updateTotal(double total);

signals:
    void emptyPressed();
    void purchased();

public slots:
    void updateTable();
    void emptyTheCart();
    void processPurchase();

private:
    QTableView* cartTable;
    QPushButton* emptyCartButton;
    QPushButton* buyButton;
    QPushButton* removeFromCartButton;
    QLabel* cartTotalLabel;

    CartModel* model;

    CartRemoveWidget* removeWidget;

    QList<CartRemoveWidget*> removeWidgets;
    QList<QPushButton*> buttonList;

    int rows;
    int columns;
};

#endif // CARTWINDOW_H
