#ifndef KAMOTSU_HELPERS_H
#define KAMOTSU_HELPERS_H

#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

#include <sqlite3.h>

#define KM_CHECK_SQLITE_DONE if (rc != SQLITE_DONE) { throw std::runtime_error(std::string("SQLite3 Step Error: ") + sqlite3_errmsg(db)); }
#define KM_CHECK_SQLITE_POINTER if (!db) { throw std::invalid_argument("Database connection pointer is null."); }
#define KM_DELETE_BY_ID_QUERY(table) "DELETE FROM " #table " WHERE id = ?;";
#define KM_SQLITE_ERROR_BIND std::runtime_error(std::string("SQLite3 Bind Error: ") + sqlite3_errmsg(db));
#define KM_SQLITE_PREPARE if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) { throw std::runtime_error(std::string("SQLite3 Prepare Error: ") + sqlite3_errmsg(db)); }
#define KM_SQLITE_STATEMENT std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)> statement(stmt, &sqlite3_finalize);

namespace kamotsu::helpers {
	std::string getColumnString(sqlite3_stmt* stmt, int colIndex);
	std::string joinTags(const std::vector<std::string>& tags, char delimiter = ',');
	std::vector<std::string> splitTags(const std::string& tags, char delimiter = ',');
	void mapColumnNames(std::unique_ptr<sqlite3_stmt, int (*)(sqlite3_stmt* pStmt)>& statement, std::unordered_map<std::string, int>& colMap);
}

#endif // !KAMOTSU_HELPERS_H
