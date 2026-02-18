#include "database.h"
#include <sqlite3.h>

Database::Database()
{
    //Terminal
    dbName = "books.sqlite";
    //Qt Creator
    //dbName = "../../books.sqlite";
}

Database::~Database() { }

std::vector<std::vector<std::string>> Database::getDatabase()
{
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
