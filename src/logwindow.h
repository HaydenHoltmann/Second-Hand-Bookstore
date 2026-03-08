#ifndef LOGWINDOW_H
#define LOGWINDOW_H

#include <QMainWindow>
#include <QObject>
#include <QStringList>

class QLabel;
class QFileSystemModel;
class QTreeView;
class QPushButton;
class QToolBar;
class QAction;
class QScrollArea;
class QStackedWidget;

class LogWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit LogWindow(QWidget* parent = nullptr);

public slots:
    void setLog();
    void toTree();

signals:

private:
    QLabel* logLabel;
    QFileSystemModel* model;
    QStringList months;
    QTreeView* tree;
    QString currentDir;

    QToolBar* topBar;
    QPushButton* backButton;
    QAction* backAction;
    QScrollArea* scrollWidget;

    QStackedWidget* stackWidget;
};

#endif // LOGWINDOW_H
