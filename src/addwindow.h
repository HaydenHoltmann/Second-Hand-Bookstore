#ifndef ADDWINDOW_H
#define ADDWINDOW_H

#include <QMainWindow>
#include <QObject>
#include <QStringList>

class InputLayout;

class AddWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit AddWindow(QWidget *parent = nullptr);
    QStringList getRecord();

public slots:
    void addRecord();

signals:
    void recordAdded();

private:
    InputLayout *inputWidget;
};

#endif // ADDWINDOW_H
