#ifndef CARTREMOVEWIDGET_H
#define CARTREMOVEWIDGET_H

#include <QObject>
#include <QWidget>

class QPushButton;
class QSpinBox;
class QHBoxLayout;

class CartRemoveWidget : public QWidget
{
    Q_OBJECT
public:
    explicit CartRemoveWidget(QWidget* parent = nullptr);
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
    void remove();
    void hideSpinBox(QString value);
    void resetSpinBox();

private:
    QPushButton* removeButton;
    QSpinBox* quantityBox;
    QHBoxLayout* layout;
    bool pressed;
};

#endif // CARTREMOVEWIDGET_H
