#include <Kamotsu/Helpers/helpers.h>

namespace kamotsu::helpers {
	std::string getColumnString(sqlite3_stmt* stmt, int colIndex)
	{
		const unsigned char* raw = sqlite3_column_text(stmt, colIndex);
		
		if (!raw) {
			return {};
		}

		int byteCount = sqlite3_column_bytes(stmt, colIndex);
		return std::string(reinterpret_cast<const char*>(raw), static_cast<std::size_t>(byteCount));
	}

	std::string joinTags(const std::vector<std::string>& tags, char delimiter)
	{
		std::string result;

		for (std::size_t i = 0; i < tags.size(); ++i) {
			if (i > 0) {
				result += delimiter;
			}

			result += '"';
			for (char character : tags[i]) {
				if (character == '"') {
					result += "\"\""; // Escape quotes.
				}
				else {
					result += character;
				}
			}
			result += '"';
		}

		return result;
	}

	std::vector<std::string> splitTags(const std::string& tags, char delimiter)
	{
		std::vector<std::string> result;
		std::string tag;
		bool quoted = false;

		for (std::size_t i = 0; i < tags.size(); ++i) {
			char character = tags[i];

			if (character == '"') {
				if (quoted && i + 1 < tags.size() && tags[i + 1] == '"') {
					tag += '"';
					++i;
				}
				else {
					quoted = !quoted;
				}
			}
			else if (character == delimiter && !quoted) {
				if (!tag.empty()) {
					result.push_back(tag);
				}
				tag.clear();
			}
			else {
				tag += character;
			}
		}

		if (!tag.empty()) {
			result.push_back(tag);
		}

		return result;
	}

	void mapColumnNames(std::unique_ptr<sqlite3_stmt, int(*)(sqlite3_stmt* pStmt)>& statement, std::unordered_map<std::string, int>& colMap)
	{
		int colCount = sqlite3_column_count(statement.get());
		for (int i = 0; i < colCount; i++) {
			const char* name = sqlite3_column_name(statement.get(), i);
			if (name) {
				colMap[name] = i;
			}
		}
	}
}