#include "database.h"
#include <sqlite3.h>

Database::Database()
{
    //Terminal
    //dbName = "books.sqlite";
    //Qt Creator
    dbName = "../../books_test.sqlite";
}

Database::~Database() { }

std::vector<std::vector<std::string>> Database::getDatabase()
{
    clearDatabase();

    sqlite3* db;
    sqlite3_stmt* statement;
    const char* tail;

    // Creates connection to db
    sqlite3_open(dbName, &db);

    //At the moment handles a single table at a time, using the below statement. How will relational tables be handled? Don't have to worry about this
    //specifically for this project, because only one table is required

    // SQL statement
    std::string sql = "SELECT * FROM inventory;";

    // sqlite3_exec(db, sql.c_str(), callback, NULL, NULL);

    // Takes SQL statement and creates a "statement" object(sqlite3_stmt)
    int exit = sqlite3_prepare_v2(db, sql.c_str(), sql.size(), &statement, &tail);

    // Error Handling
    if (exit != SQLITE_OK)
    {
        // TODO: Add error handling
        //  Do stuff
    }

    // Get column names
    for (int i = 0; i < sqlite3_column_count(statement); i++)
    {
        dbColumns.push_back(sqlite3_column_name(statement, i));
    }

    // Steps into first row of the tab
    exit = sqlite3_step(statement);

    //TODO: Make sure that if an entry is null, it saved in the vector as "". Every column should have the same number of rows
    // Loop through every entry in every column
    for (int i = 0; i < sqlite3_column_count(statement); i++)
    {
        std::vector<std::string> inputVector;

        // Loop entries in single column
        while (exit == SQLITE_ROW)
        {
            // Convert const unsigned char* to a string
            std::string rowValue = std::string(reinterpret_cast<const char*>(sqlite3_column_text(statement, i)));

            // Add all values in the column into the temporary vector
            inputVector.push_back(rowValue);

            // Step into the next row
            exit = sqlite3_step(statement);
        }

        // Add temporary vector to the db vector
        dbVector.push_back(inputVector);
        // Empty temporary vector
        inputVector.clear();

        // Reset statement object to the first row
        exit = sqlite3_reset(statement);
        exit = sqlite3_step(statement);
    }

    sqlite3_finalize(statement);

    sqlite3_close(db);

    //This vector holds 11 vectors that hold 200 rows. Therefore it's a vector of columns
    return dbVector;
}

// Callback function repeats for each record
int Database::callback(void* returnValue, int argc, char** argv, char** columnName)
{
    int* count = static_cast<int*>(returnValue);

    // argc = 11, argv = 11 values, columnName = 11 headers
    for (int i = 0; i < argc; i++)
    {
        //std::cout << columnName[i] << ": " << argv[i] << std::endl;
        //std::cout << std::endl;

        *count = atoi(argv[i]);
    }

    return 0;
}

void Database::outputDatabase()
{
    if(!dbVector.empty())
    {
        for (int j = 0; j < dbVector[0].size(); j++)
        {
            for (int i = 0; i < dbVector.size(); i++)
            {
                std::cout << dbVector[i][j] << " | ";
            }
            std::cout << std::endl;
        }
    }
    else
    {
        std::cout << "Database is empty" << std::endl;
    }
}

std::vector<std::string> Database::getColumns()
{
    return dbColumns;
}

void Database::removeRecords(std::vector<std::string> recordIDs)
{
    if (recordIDs.size() == 0)
    {
        return;
    }

    // Test
    std::cout << "removeRecords() in Database is running ..." << std::endl;
    for (int y = 0; y < recordIDs.size(); y++)
    {
        std::cout << "Record ID: " << recordIDs[y] << std::endl;
    }
    // Test
    sqlite3* db;

    int exit = sqlite3_open(dbName, &db);

    if(exit != SQLITE_OK)
    {
        //Handle Error
        std::cerr << "Failed to open DB. (" << exit << ")" << std::endl;
    }

    // Sort recordIDs from biggest to smallest-------
    std::vector<std::string> sortedIDs;
    int max = std::stoi(recordIDs[0]);
    int index = 0;

    while (recordIDs.size() > 0) {
        for (int i = 0; i < recordIDs.size(); i++) {
            if (std::stoi(recordIDs[i]) > max) {
                max = std::stoi(recordIDs[i]);
                index = i;
            }
        }

        sortedIDs.push_back(std::to_string(max));
        recordIDs.erase(recordIDs.begin() + index);
        max = std::stoi(recordIDs[0]);
        index = 0;
    }

    // NOTE: books is backed up

    //Delete recordID books from DB-------
    for (int k = 0; k < sortedIDs.size(); k++) {
        std::string sql = "DELETE FROM inventory \
                           WHERE book_id="
                          + sortedIDs[k] + ";";

        exit = sqlite3_exec(db, sql.c_str(), NULL, 0, NULL);
    }

    //Refresh book_id after the final record is removed-------
    int lastIndexID = std::stoi(sortedIDs[sortedIDs.size() - 1]);
    refreshDatabaseID(std::to_string(lastIndexID));
}

int Database::updateRecord(std::string recordID, std::vector<std::string> record)
{
    sqlite3* db;

    int exit = sqlite3_open(dbName, &db);

    if (exit != SQLITE_OK) {
        //Handle Error
    }

    std::string sql = "UPDATE inventory \
SET book_name = '" + record[0]
                      + "', book_author = '" + record[1] + "', book_publish_date = '" + record[2]
                      + "', book_publisher = '" + record[3] + "', book_genre = '" + record[4]
                      + "', book_isbn = '" + record[5] + "', book_isbn_13 = '" + record[6]
                      + "', book_price = '" + record[7] + "', book_quantity = " + record[8]
                      + ", book_condition = '" + record[9] + "' \
WHERE book_id = " + recordID
                      + ";";

    exit = sqlite3_exec(db, sql.c_str(), NULL, 0, NULL);

    std::cout << sql << std::endl;

    if (exit != SQLITE_OK)
    {
        std::cerr << "There was an issue updating record." << std::endl;
    }

    return exit;
}

void Database::refreshDatabaseID(std::string lastOrderedID)
{
    std::vector<std::string> bookNames;

    sqlite3* db;
    sqlite3_stmt* statement;
    const char* tail;

    //Open connection to db
    int exit = sqlite3_open(dbName, &db);

    if (exit != SQLITE_OK) {
        //Handle Error
        std::cerr << "DB failed to open (" << exit << ")" << std::endl;
    }

    std::string sql = "SELECT * FROM inventory";

    exit = sqlite3_prepare_v2(db, sql.c_str(), sql.size(), &statement, &tail);

    if (exit != SQLITE_OK) {
        //Handle Error
        std::cerr << "Statement failed to prepare (" << exit << ")" << std::endl;
    }

    exit = sqlite3_step(statement);

    //Get book names(Books have already been removed)-------
    while (exit == SQLITE_ROW) {
        bookNames.push_back(
            std::string(reinterpret_cast<const char*>(sqlite3_column_text(statement, 1))));

        exit = sqlite3_step(statement);
    }

    //Reset all the book ids-------
    for (int i = 0; i < bookNames.size(); i++) {
        sql = "UPDATE inventory \
            SET book_id="
              + std::to_string(i + 1) + " \
            WHERE book_name='"
              + bookNames[i] + "';";

        exit = sqlite3_exec(db, sql.c_str(), NULL, 0, NULL);
    }
}

int Database::getRows()
{
    int rows = 0;
    sqlite3* db;

    int exit = sqlite3_open(dbName, &db);

    if (exit != SQLITE_OK) {
        //Handle Error
    }

    std::string sql = "SELECT COUNT(*) FROM inventory";

    exit = sqlite3_exec(db, sql.c_str(), callback, &rows, NULL);

    return rows;
}

int Database::addRecord(std::vector<std::string> record)
{
    std::cout << "Add Record is running..." << std::endl;

    sqlite3* db;

    int exit = sqlite3_open(dbName, &db);
    int newBookID = getRows() + 1;

    if (exit != SQLITE_OK) {
        //Handle Error
    }

    if (record.size() == 10) {
        std::string sql = "INSERT INTO inventory \
                      VALUES ("
                          + std::to_string(newBookID) + ", '" + record[0] + "', '" + record[1]
                          + "', '" + record[2] + "', '" + record[3] + "', '" + record[4] + "', '"
                          + record[5] + "', '" + record[6] + "', '" + record[7] + "', " + record[8]
                          + ", '" + record[9] + "');";

        std::cout << sql << std::endl;

        exit = sqlite3_exec(db, sql.c_str(), NULL, 0, NULL);
    }

    return exit;
}

void Database::clearDatabase()
{
    dbColumns.clear();
    dbVector.clear();
}
