#include "database.h"
#include <sqlite3.h>

Database::Database() { }

Database::~Database() { }

std::vector<std::vector<std::string>> Database::get_database()
{
    std::vector<std::vector<std::string>> dbOutput;
    sqlite3* db;

    return dbOutput;
}
