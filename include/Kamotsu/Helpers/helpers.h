#ifndef KAMOTSU_HELPERS_H
#define KAMOTSU_HELPERS_H

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include <sqlite3.h>

namespace kamotsu::helpers {
	std::string getColumnString(sqlite3_stmt* stmt, int colIndex);
	std::string joinTags(const std::vector<std::string>& tags, char delimiter = ',');
	std::vector<std::string> splitTags(const std::string& tags, char delimiter = ',');
}

#endif // !KAMOTSU_HELPERS_H
