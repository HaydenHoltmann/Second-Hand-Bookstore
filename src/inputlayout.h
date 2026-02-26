#ifndef INPUTLAYOUT_H
#define INPUTLAYOUT_H

#include <QObject>
#include <QStringList>
#include <QWidget>

class QVBoxLayout;
class QLineEdit;
class QLabel;
class QComboBox;
class QSpinBox;
class QDateEdit;
class QPushButton;
class QMessageBox;
class QDoubleSpinBox;

class InputLayout : public QWidget
{
    Q_OBJECT
public:
    explicit InputLayout(QWidget *parent = nullptr);
    QStringList getRecord();

    enum buttonType { ADD = 0, EDIT = 1 };

    void setMainButton(buttonType type);
    void setFields(QStringList fields);

public slots:
    void addBook();
signals:
    void recordAdded();

private:
    QVBoxLayout *layout;

    //Line Edits
    QLineEdit *nameEdit;
    QLineEdit *authorEdit;
    QLineEdit *publisherEdit;
    QLineEdit *genreEdit;
    QLineEdit *isbnEdit;
    QLineEdit *isbn13Edit;

    //Spin Boxes
    QSpinBox *quantityBox;
    QDoubleSpinBox *priceBox;

    //Combo Boxes
    QComboBox *conditionBox;

    //Date Edit
    QDateEdit *publishDateEdit;

    //Labels
    QLabel *bookIDLabel;
    QLabel *nameLabel;
    QLabel *authorLabel;
    QLabel *publishDateLabel;
    QLabel *publisherLabel;
    QLabel *genreLabel;
    QLabel *isbnLabel;
    QLabel *isbn13Label;
    QLabel *priceLabel;
    QLabel *quantityLabel;
    QLabel *conditionLabel;

    //Buttons
    QPushButton *addButton;
    QPushButton *editButton;

    //Message Boxes
    QMessageBox *emptyWarningMessage;
    QMessageBox *sureMessage;

    QStringList record;
};

#endif // INPUTLAYOUT_H
