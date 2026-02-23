#ifndef CARTWINDOW_H
#define CARTWINDOW_H

#include <QMainWindow>
#include <vector>

class QTableView;
class QPushButton;
class CartModel;
class QLabel;
class BookDelegate;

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
    QLabel* cartTotalLabel;

    CartModel* model;
};

#endif // CARTWINDOW_H
