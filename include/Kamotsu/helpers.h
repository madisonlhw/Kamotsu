#ifndef KAMOTSU_HELPERS_H
#define KAMOTSU_HELPERS_H

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include <sqlite3.h>

namespace kamotsu
{
    std::string getColumnString(sqlite3_stmt *stmt, int colIndex);
    std::string joinTags(const std::vector<std::string> &tags, char delimiter = ',');
    std::vector<std::string> splitTags(const std::string &tags, char delimiter = ',');

    void mapColumnNames(const std::unique_ptr<sqlite3_stmt, int (*)(sqlite3_stmt *pStmt)> &statement, std::unordered_map<std::string, int> &colMap);
}

#endif // KAMOTSU_HELPERS_H
