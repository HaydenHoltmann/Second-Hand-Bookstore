#include "cartlog.h"
#include <chrono>
#include <ctime>
#include <fstream>
#include <iostream>

CartLog::CartLog()
{
    //Get Path
    std::string homePath = std::getenv("HOME");

    directoryPath = homePath + "/Book_Logs";

    //Find date
    const std::chrono::time_point now{std::chrono::system_clock::now()};
    const std::chrono::year_month_day currentDate{std::chrono::floor<std::chrono::days>(now)};

    std::vector<std::string> monthNames = {"January",
                                           "February",
                                           "March",
                                           "April",
                                           "May",
                                           "June",
                                           "July",
                                           "August",
                                           "September",
                                           "October",
                                           "November",
                                           "December"};

    std::string year = std::to_string(static_cast<int>(currentDate.year()));
    std::string month = monthNames[static_cast<unsigned>(currentDate.month()) - 1];
    std::string day = std::to_string(static_cast<unsigned>(currentDate.day()));

    //Creates folders if doesn't exist. If exists, does nothing, doesn't overwrite
    std::filesystem::create_directories(directoryPath.append(year + "/" + month + "/" + day));

    //Create log count
    logCountPath = directoryPath;

    logCountPath.append("log_count.txt");

    if (!std::filesystem::exists(logCountPath)) {
        std::ofstream logCount(logCountPath.string(), std::ios_base::out);

        logCount << 0;

        logCount.close();
    } else {
        std::cout << "File exists" << std::endl;
    }
}

int CartLog::createLog()
{
    //TODO: Append log info to log file, if doesn't create it

    /*
    std::string output;

    std::ifstream file(path.string());

    if (!file.is_open()) {
        std::cerr << "File failed to open" << std::endl;
    }

    while (std::getline(file, output)) {
        std::cout << output << std::endl;
    }

    file.close();
*/

    return OK;
}

int CartLog::addLog(std::vector<std::vector<std::string> > log)
{
    //Add file name to path
    directoryPath.append("log.txt");

    //Open file as a stream to append
    std::ofstream file(directoryPath.string(), std::ios_base::app);

    //Check if file is open
    if (!file.is_open()) {
        std::cerr << "File failed to open" << std::endl;
    }

    //Add contents to file
    int size = 0;

    //Check what happens when there are no books(sale shouldn't be able to be done with no books though)
    if (log.size() > 0) {
        size = log[0].size();
    }

    //Set decimal precision
    file << std::fixed;
    file << std::setprecision(2);

    //Sale ID-------
    //Log Count Input
    std::ifstream logCountFileIn(logCountPath.string(), std::ios_base::in);

    std::string logInput;

    std::getline(logCountFileIn, logInput);

    int logCount = std::stoi(logInput);

    logCountFileIn.close();

    //Log Count Output
    std::ofstream logCountFileOut(logCountPath.string(), std::ios_base::out);

    logCount++;

    logCountFileOut << std::to_string(logCount);

    logCountFileOut.close();

    //Set sale ID
    file << "ID: " << logCount << std::endl;

    //Time-------
    std::time_t timestamp;
    std::time(&timestamp);

    std::tm* localStamp = std::localtime(&timestamp);
    file << localStamp->tm_hour << ":" << localStamp->tm_min << ":" << localStamp->tm_sec
         << std::endl;

    double cartTotal = 0;

    file << std::endl;

    //Items sold-------
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < log.size(); j++) {
            file << log[j][i] << " | ";

            if (j == PRICE) {
                cartTotal += (std::stod(log[j][i]) * std::stod(log[QUANTITY][i]));
            }
        }
        file << std::endl;
    }

    file << std::endl;

    //Pricing-------
    double vatPercentage = 15.00 / 100.00;
    double vatValue = cartTotal * vatPercentage;

    //Actual Price
    double price = cartTotal - vatValue;

    file << "Price: R" << price << std::endl;

    //VAT
    file << "VAT: R" << vatValue << std::endl;

    //Sticker Price(the price in the db)
    file << "Total: R" << cartTotal << std::endl;

    file << std::endl;
    file << "--------------------------------------------------------------------------------------"
            "---------------------------------------------------"
         << std::endl;
    file << std::endl;

    file.close();

    return OK;
}
