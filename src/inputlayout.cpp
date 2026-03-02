#include "inputlayout.h"
#include <QComboBox>
#include <QDateEdit>
#include <QDebug>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QSpinBox>
#include <QVBoxLayout>

InputLayout::InputLayout(QWidget *parent)
    : QWidget{parent}
{
    layout = new QVBoxLayout;
    changes = false;

    updateList.push_back(QString());
    updateList.push_back(QString());
    updateList.push_back(QString());

    //Line Edits
    nameEdit = new QLineEdit();
    authorEdit = new QLineEdit;
    publisherEdit = new QLineEdit;
    isbnEdit = new QLineEdit;
    isbn13Edit = new QLineEdit;

    //Limits isbn input to the correct number of integers
    QRegularExpression re;
    re.setPattern("[0-9]{10}");
    QRegularExpressionValidator *validator = new QRegularExpressionValidator(re);

    isbnEdit->setValidator(validator);

    QRegularExpression re13("[0-9]{13}");
    QRegularExpressionValidator *validator13 = new QRegularExpressionValidator(re13);

    isbn13Edit->setValidator(validator13);

    //Spin Boxes
    quantityBox = new QSpinBox;
    priceBox = new QDoubleSpinBox;

    //Combo Boxes
    conditionBox = new QComboBox;
    genreBox = new QComboBox;

    QStringList conditions;
    conditions.append("poor");
    conditions.append("good");
    conditions.append("great");

    conditionBox->addItems(conditions);
    conditionBox->clearEditText();

    QStringList genre = (QStringList() << "Adventure"
                                       << "Architecture"
                                       << "Art"
                                       << "Business"
                                       << "Cooking"
                                       << "Crime"
                                       << "Drama"
                                       << "Economics"
                                       << "Education"
                                       << "Environment"
                                       << "Fantasy"
                                       << "Fiction"
                                       << "Geography"
                                       << "Health"
                                       << "History"
                                       << "Historical"
                                       << "Inspirational"
                                       << "Law"
                                       << "Legal"
                                       << "Linguistics"
                                       << "Literary"
                                       << "Marketing"
                                       << "Memoir"
                                       << "Music"
                                       << "Mystery"
                                       << "Mythology"
                                       << "Nature"
                                       << "Philosophy"
                                       << "Poetry"
                                       << "Politics"
                                       << "Psychology"
                                       << "Religion"
                                       << "Romance"
                                       << "Sci-Fi"
                                       << "Science"
                                       << "Self-Help"
                                       << "Social Science"
                                       << "Sociology"
                                       << "Technology"
                                       << "Thriller"
                                       << "Travel"
                                       << "Writing");

    genreBox->addItems(genre);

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
    requiredNoticeLabel = new QLabel("All fields with a * are required to be filled.");

    //Buttons
    addButton = new QPushButton("Add");
    editButton = new QPushButton("Change");
    clearButton = new QPushButton("Clear");

    layout->addWidget(requiredNoticeLabel);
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
    layout->addWidget(genreBox);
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

    //Object Names
    nameEdit->setObjectName("book_name");
    authorEdit->setObjectName("book_author");
    publisherEdit->setObjectName("book_publisher");
    genreBox->setObjectName("book_genre");
    isbnEdit->setObjectName("book_isbn");
    isbn13Edit->setObjectName("book_isbn_13");
    quantityBox->setObjectName("book_quantity");
    priceBox->setObjectName("book_price");
    conditionBox->setObjectName("book_condition");
    publishDateEdit->setObjectName("book_publish_date");

    //This window-------
    this->setLayout(layout);

    //Signals and Slots-------
    connect(addButton, SIGNAL(clicked(bool)), this, SLOT(addBook()));
    connect(editButton, SIGNAL(clicked(bool)), this, SLOT(changeBook()));
    connect(clearButton, SIGNAL(clicked(bool)), this, SLOT(clearFields()));

    connect(nameEdit, SIGNAL(textEdited(QString)), this, SLOT(changesMade()));
    connect(authorEdit, SIGNAL(textEdited(QString)), this, SLOT(changesMade()));
    connect(publisherEdit, SIGNAL(textEdited(QString)), this, SLOT(changesMade()));
    connect(isbnEdit, SIGNAL(textEdited(QString)), this, SLOT(changesMade()));
    connect(isbn13Edit, SIGNAL(textEdited(QString)), this, SLOT(changesMade()));

    connect(quantityBox, SIGNAL(editingFinished()), this, SLOT(changesMade()));
    connect(priceBox, SIGNAL(editingFinished()), this, SLOT(changesMade()));
    connect(conditionBox, SIGNAL(activated(int)), this, SLOT(changesMade()));
    connect(genreBox, SIGNAL(activated(int)), this, SLOT(changesMade()));

    connect(publishDateEdit, SIGNAL(editingFinished()), this, SLOT(changesMade()));
}

QStringList InputLayout::getRecord()
{
    return record;
}

QString InputLayout::getBookID()
{
    return bookID;
}

void InputLayout::setMainButton(buttonType type)
{
    if (type == ADD) {
        layout->addWidget(addButton);
        layout->addWidget(clearButton);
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
        genreBox->setCurrentText(fields[5]);
        isbnEdit->setText(fields[6]);
        isbn13Edit->setText(fields[7]);

        priceBox->setValue(fields[8].toDouble());
        quantityBox->setValue(fields[9].toInt());

        conditionBox->setCurrentText(fields[10]);
    }
}

void InputLayout::clearFields()
{
    nameEdit->clear();
    authorEdit->clear();

    publishDateEdit->setDate(QDate(QDate::currentDate()));

    publisherEdit->clear();
    isbnEdit->clear();
    isbn13Edit->clear();

    priceBox->setValue(0);
    quantityBox->setValue(0);

    conditionBox->setCurrentIndex(0);
    genreBox->clear();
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

            if (isbnEdit->text().size() > 0 && isbnEdit->text().size() < 10
                || isbn13Edit->text().size() > 0 && isbn13Edit->text().size() < 13) {
                emptyWarningMessage->setText("You left some important fields empty and your ISBNs "
                                             "are incorrect. Remove them or put a valid ISBN.");

            } else {
                emptyWarningMessage->setText("You left some important fields empty.");
            }

            emptyWarningMessage->setStandardButtons(QMessageBox::Ok);

            emptyWarningMessage->show();

        } else if (isbnEdit->text().size() > 0 && isbnEdit->text().size() < 10
                   || isbn13Edit->text().size() > 0 && isbn13Edit->text().size() < 13) {
            QMessageBox *isbnMessage = new QMessageBox(this);

            isbnMessage->setText("Your ISBNs are incorrect, remove them or put a valid ISBN");

            isbnMessage->setStandardButtons(QMessageBox::Ok);

            isbnMessage->show();

        } else {
            record.clear();

            record.append(nameEdit->text());
            record.append(authorEdit->text());
            record.append(publishDateEdit->text());
            record.append(publisherEdit->text());
            record.append(genreBox->currentText());
            record.append(isbnEdit->text());
            record.append(isbn13Edit->text());
            record.append(priceBox->text().replace(",", "."));
            record.append(quantityBox->text());
            record.append(conditionBox->currentText());

            emit recordAdded();

            nameEdit->clear();
            authorEdit->clear();
            publishDateEdit->setDate(QDate::currentDate());
            publisherEdit->clear();
            genreBox->clear();
            isbnEdit->clear();
            isbn13Edit->clear();
            priceBox->setValue(0);
            quantityBox->setValue(0);
            conditionBox->setCurrentIndex(0);
        }
    }
}

void InputLayout::changeBook()
{
    if (changes == false) {
        noChanges = new QMessageBox(this);

        noChanges->setText("No changes were made to this book.");
        noChanges->setStandardButtons(QMessageBox::Ok);

        noChanges->show();
    } else {
        sureMessage = new QMessageBox(this);

        sureMessage->setText("Are you sure you want to make these changes?");
        sureMessage->setStandardButtons(QMessageBox::Yes | QMessageBox::No);

        if (sureMessage->exec() == QMessageBox::Yes) {
            if (nameEdit->text() == "" || authorEdit->text() == "" || priceBox->value() == 0
                || quantityBox->value() == 0) {
                emptyWarningMessage = new QMessageBox(this);

                if (isbnEdit->text().size() > 0 && isbnEdit->text().size() < 10
                    || isbn13Edit->text().size() > 0 && isbn13Edit->text().size() < 13) {
                    emptyWarningMessage->setText(
                        "You left some important fields empty and your ISBNs "
                        "are incorrect. Remove them or put a valid ISBN.");

                } else {
                    emptyWarningMessage->setText("You left some important fields empty.");
                }

                emptyWarningMessage->setStandardButtons(QMessageBox::Ok);

                emptyWarningMessage->show();
            } else if (isbnEdit->text().size() > 0 && isbnEdit->text().size() < 10
                       || isbn13Edit->text().size() > 0 && isbn13Edit->text().size() < 13) {
                QMessageBox *isbnMessage = new QMessageBox(this);

                isbnMessage->setText("Your ISBNs are incorrect, remove them or put a valid ISBN");

                isbnMessage->setStandardButtons(QMessageBox::Ok);

                isbnMessage->show();

            } else {
                record.clear();

                bookID = bookIDLabel->text().at(bookIDLabel->text().size() - 1);

                record.append(nameEdit->text());
                record.append(authorEdit->text());
                record.append(publishDateEdit->text());
                record.append(publisherEdit->text());
                record.append(genreBox->currentText());
                record.append(isbnEdit->text());
                record.append(isbn13Edit->text());
                record.append(priceBox->text().replace(",", "."));
                record.append(quantityBox->text());
                record.append(conditionBox->currentText());

                emit recordChanged();
            }
        }
    }
}

void InputLayout::changesMade()
{
    changes = true;
}
