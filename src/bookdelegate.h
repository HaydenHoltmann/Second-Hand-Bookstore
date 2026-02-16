#ifndef BOOKDELEGATE_H
#define BOOKDELEGATE_H

#include <QObject>
#include <QStyledItemDelegate>

class BookDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    BookDelegate();
};

#endif // BOOKDELEGATE_H
