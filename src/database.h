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
    static int callback(void* returnValue, int argc, char** argv, char** azColName);
    void outputDatabase();
    std::vector<std::string> getColumns();
    void setDatabase(std::vector<std::vector<std::string>> database);
    void removeRecords(std::vector<std::string> recordIDs);
    int updateRecord(std::string recordID, std::vector<std::string> record);
    void refreshDatabaseID(std::string lastOrderedID);
    int getRows();
    int addRecord(std::vector<std::string> record);
    void clearDatabase();

    enum errorCodes { OK = 0 };

private:
    const char* dbName;
    std::vector<std::string> dbColumns;
    std::vector<std::vector<std::string>> dbVector;
};
