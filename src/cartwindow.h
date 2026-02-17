#ifndef CARTWINDOW_H
#define CARTWINDOW_H

#include <QMainWindow>
#include <vector>

class QTableView;
class QPushButton;
class CartModel;

class CartWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit CartWindow(QWidget* parent = nullptr);

signals:

public slots:
    void updateTable();

private:
    QTableView* cartTable;
    QPushButton* emptyCartButton;
    QPushButton* buyButton;

    CartModel* model;
};

#endif // CARTWINDOW_H
