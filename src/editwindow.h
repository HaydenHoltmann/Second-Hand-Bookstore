#ifndef EDITWINDOW_H
#define EDITWINDOW_H

#include <QMainWindow>
#include <QObject>
#include <QStringList>

class InputLayout;

class EditWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit EditWindow(QWidget *parent = nullptr);
    void setInputLayoutFields(QStringList input);
    QStringList getRecord();
    QString getBookID();

public slots:
    void changeRecord();

signals:
    void recordChanged();

private:
    InputLayout *inputWidget;
};

#endif // EDITWINDOW_H
