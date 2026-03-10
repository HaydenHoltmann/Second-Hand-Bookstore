#ifndef CARTADDWIDGET_H
#define CARTADDWIDGET_H

#include <QObject>
#include <QWidget>

class QPushButton;
class QSpinBox;
class QHBoxLayout;

class CartAddWidget : public QWidget
{
    Q_OBJECT
public:
    explicit CartAddWidget(QWidget* parent = nullptr);
    void setSpinMax(int max);
    void setSpinMin(int min);
    void setButtonMaxSize(int width, int height);
    QPushButton* getButton();
    QSpinBox* getSpinBox();
    void setSpinZero();

signals:
    void buttonPressed(bool);

public slots:
    void test();
    void add();
    void hideSpinBox(QString value);
    void resetSpinBox();

private:
    QPushButton* addButton;
    QSpinBox* quantityBox;
    QHBoxLayout* layout;
    bool pressed;
};

#endif // CARTADDWIDGET_H
