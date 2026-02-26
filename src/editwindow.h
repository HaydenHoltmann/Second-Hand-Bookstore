#ifndef EDITWINDOW_H
#define EDITWINDOW_H

#include <QMainWindow>
#include <QObject>

class EditWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit EditWindow(QWidget *parent = nullptr);

signals:
};

#endif // EDITWINDOW_H
