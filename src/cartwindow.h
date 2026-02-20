#ifndef CARTWINDOW_H
#define CARTWINDOW_H

#include <QMainWindow>
#include <vector>

class QTableView;
class QPushButton;
class CartModel;
class QMessageBox;

class CartWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit CartWindow(QWidget* parent = nullptr);

signals:
    void emptyPressed();

public slots:
    void updateTable();
    void emptyTheCart();

private:
    QTableView* cartTable;
    QPushButton* emptyCartButton;
    QPushButton* buyButton;

    CartModel* model;

    QMessageBox* emptyCartMessage;
};

#endif // CARTWINDOW_H
