#include <iostream>
#include <sqlite3.h>
#include <vector>

class Database
{
public:
    Database();
    ~Database();
    std::vector<std::vector<std::string>> get_database();
    static int callback(void* notUsed, int argc, char** argv, char** azColName)
    {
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

private:
};
