#include "inputlayout.h"
#include <QComboBox>
#include <QDateEdit>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

InputLayout::InputLayout(QWidget *parent)
    : QWidget{parent}
{
    layout = new QVBoxLayout;

    //Line Edits
    nameEdit = new QLineEdit();
    authorEdit = new QLineEdit;
    publisherEdit = new QLineEdit;
    genreEdit = new QLineEdit;
    isbnEdit = new QLineEdit;
    isbn13Edit = new QLineEdit;

    //Spin Boxes
    quantityBox = new QSpinBox;
    priceBox = new QSpinBox;

    //Combo Boxes
    conditionBox = new QComboBox;

    QStringList conditions;
    conditions.append("poor");
    conditions.append("good");
    conditions.append("great");

    conditionBox->addItems(conditions);
    conditionBox->clearEditText();

    //Date Edit
    publishDateEdit = new QDateEdit(QDate::currentDate());

    publishDateEdit->setDisplayFormat("dd/MM/yyyy");

    //Labels
    bookIDLabel = new QLabel();
    nameLabel = new QLabel("Book Name *");
    authorLabel = new QLabel("Author *");
    publishDateLabel = new QLabel("Date Published");
    publisherLabel = new QLabel("Publisher");
    genreLabel = new QLabel("Genre");
    isbnLabel = new QLabel("ISBN");
    isbn13Label = new QLabel("ISBN13");
    priceLabel = new QLabel("Price *");
    quantityLabel = new QLabel("Quantity *");
    conditionLabel = new QLabel("Condition");

    //Buttons
    addButton = new QPushButton("Add");

    layout->addWidget(bookIDLabel);
    layout->addWidget(nameLabel);
    layout->addWidget(nameEdit);
    layout->addWidget(authorLabel);
    layout->addWidget(authorEdit);
    layout->addWidget(publishDateLabel);
    layout->addWidget(publishDateEdit);
    layout->addWidget(publisherLabel);
    layout->addWidget(publisherEdit);
    layout->addWidget(genreLabel);
    layout->addWidget(genreEdit);
    layout->addWidget(isbnLabel);
    layout->addWidget(isbnEdit);
    layout->addWidget(isbn13Label);
    layout->addWidget(isbn13Edit);
    layout->addWidget(priceLabel);
    layout->addWidget(priceBox);
    layout->addWidget(quantityLabel);
    layout->addWidget(quantityBox);
    layout->addWidget(conditionLabel);
    layout->addWidget(conditionBox);
    layout->addWidget(addButton);

    //This window-------
    this->setLayout(layout);

    //Signals and Slots-------
    connect(addButton, SIGNAL(clicked(bool)), this, SLOT(addBook()));
}

QStringList InputLayout::getRecord()
{
    return record;
}

void InputLayout::addBook()
{
    sureMessage = new QMessageBox(this);

    sureMessage->setText("Are you sure you want to add this book?");
    sureMessage->setStandardButtons(QMessageBox::Yes | QMessageBox::No);

    if (sureMessage->exec() == QMessageBox::Yes) {
        if (nameEdit->text() == "" || authorEdit->text() == "" || priceBox->value() == 0
            || quantityBox->value() == 0) {
            emptyWarningMessage = new QMessageBox(this);
            emptyWarningMessage->setText("You left some important fields empty.");
            emptyWarningMessage->setStandardButtons(QMessageBox::Ok);

            emptyWarningMessage->show();
        } else {
            record.append(nameEdit->text());
            record.append(authorEdit->text());
            record.append(publishDateEdit->text());
            record.append(publisherEdit->text());
            record.append(genreEdit->text());
            record.append(isbnEdit->text());
            record.append(isbn13Edit->text());
            record.append(priceBox->text());
            record.append(quantityBox->text());
            record.append(conditionBox->currentText());

            emit recordAdded();
        }
    }
}
