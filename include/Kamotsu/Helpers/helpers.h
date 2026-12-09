#ifndef KAMOTSU_HELPERS_H
#define KAMOTSU_HELPERS_H

#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include <sqlite3.h>

#define CHECK_SQLITE_DONE if (rc != SQLITE_DONE) { throw std::runtime_error(std::string("SQLite3 Step Error: ") + sqlite3_errmsg(db)); }
#define CHECK_SQLITE_POINTER if (!db) { throw std::invalid_argument("Database connection pointer is null."); }

namespace kamotsu::helpers {
	std::string getColumnString(sqlite3_stmt* stmt, int colIndex);
	std::string joinTags(const std::vector<std::string>& tags, char delimiter = ',');
	std::vector<std::string> splitTags(const std::string& tags, char delimiter = ',');
	void mapColumnNames(std::unique_ptr<sqlite3_stmt, int (*)(sqlite3_stmt* pStmt)>& statement, std::unordered_map<std::string, int>& colMap);
}

#endif // !KAMOTSU_HELPERS_H
