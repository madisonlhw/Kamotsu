#ifndef KAMOTSU_HELPERS_COLUMN_STRING_H
#define KAMOTSU_HELPERS_COLUMN_STRING_H

#include <string>

#include <sqlite3.h>

namespace kamotsu::helpers {
	std::string getColumnString(sqlite3_stmt* stmt, int colIndex);
}

#endif // KAMOTSU_HELPERS_COLUMN_STRING_H