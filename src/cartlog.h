#ifndef CARTLOG_H
#define CARTLOG_H

#include <filesystem>
#include <string>
#include <vector>

class CartLog
{
public:
    CartLog();
    enum errorCodes { OK = 0 };
    enum columns
    {
        PRICE = 8,
        QUANTITY = 9
    };
    int createLog();
    int addLog(std::vector<std::vector<std::string>> log);

private:
    std::filesystem::path directoryPath;
    std::filesystem::path logCountPath;
};

#endif // CARTLOG_H
