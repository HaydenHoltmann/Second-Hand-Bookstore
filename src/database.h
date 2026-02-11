#include <iostream>
#include <sqlite3.h>
#include <vector>

//Database doesn't need to be a Singleton because it's a class for interacting with databases, therefore different instances can be interacting
//with different databases

class Database
{
public:
    Database();
    ~Database();
    std::vector<std::vector<std::string>> getDatabase();
    // Callback function repeats for each record
    static int callback(void* notUsed, int argc, char** argv, char** azColName)
    {
        // argc = 11, argv = 11 values, azColName = 11 headers
        for (int i = 0; i < argc; i++)
        {
            std::cout << azColName[i] << ": " << argv[i] << std::endl;
        }
        /*Output Example:
         book_id: 0
         book_name: name
         book_author: author_name
         ...
         */

        return 0;
    }
    void outputDatabase();
    std::vector<std::string> getColumns();

private:
    const char* dbName;
    std::vector<std::string> dbColumns;
    std::vector<std::vector<std::string>> dbVector;
};
