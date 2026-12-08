#include <Kamotsu/Helpers/column_string.h>

namespace kamotsu::helpers {
	std::string getColumnString(sqlite3_stmt* stmt, int colIndex)
	{
		const unsigned char* raw = sqlite3_column_text(stmt, colIndex);
		return raw ? reinterpret_cast<const char*>(raw) : "";
	}
}