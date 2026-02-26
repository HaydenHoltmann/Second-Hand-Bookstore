#include "inputlayout.h"
#include <QComboBox>
#include <QDateEdit>
#include <QDebug>
#include <QDoubleSpinBox>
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
    priceBox = new QDoubleSpinBox;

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

    publishDateEdit->setDisplayFormat("yyyy-MM-dd");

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
    editButton = new QPushButton("Change");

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

    //This window-------
    this->setLayout(layout);

    //Signals and Slots-------
    connect(addButton, SIGNAL(clicked(bool)), this, SLOT(addBook()));
}

QStringList InputLayout::getRecord()
{
    return record;
}

void InputLayout::setMainButton(buttonType type)
{
    if (type == ADD) {
        layout->addWidget(addButton);
    } else if (type == EDIT) {
        layout->addWidget(editButton);
    }
}

void InputLayout::setFields(QStringList fields)
{
    if (fields.size() == 11) {
        bookIDLabel->setText(QString("Book ID: %0").arg(fields[0]));
        nameEdit->setText(fields[1]);
        authorEdit->setText(fields[2]);

        QStringList date = fields[3].split("-");
        publishDateEdit->setDate(QDate(date[0].toInt(), date[1].toInt(), date[2].toInt()));

        publisherEdit->setText(fields[4]);
        genreEdit->setText(fields[5]);
        isbnEdit->setText(fields[6]);
        isbn13Edit->setText(fields[7]);

        priceBox->setValue(fields[8].toDouble());
        quantityBox->setValue(fields[9].toInt());

        conditionBox->setCurrentText(fields[10]);
    }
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

            nameEdit->clear();
            authorEdit->clear();
            publishDateEdit->setDate(QDate::currentDate());
            publisherEdit->clear();
            genreEdit->clear();
            isbnEdit->clear();
            isbn13Edit->clear();
            priceBox->setValue(0);
            quantityBox->setValue(0);
            conditionBox->setCurrentIndex(0);

            //TODO: Add successfully added message, but get confirmation from the db or model of changes
        }
    }
}
