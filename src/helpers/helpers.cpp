#include <Kamotsu/Helpers/helpers.h>

namespace kamotsu::helpers {
	std::string getColumnString(sqlite3_stmt* stmt, int colIndex)
	{
		const unsigned char* raw = sqlite3_column_text(stmt, colIndex);
		return raw ? reinterpret_cast<const char*>(raw) : "";
	}

	std::string joinTags(const std::vector<std::string>& tags, char delimiter)
	{
		std::string result;

		for (std::size_t i = 0; i < tags.size(); i++) {
			if (i > 0) {
				result += delimiter;
			}
			result += tags[i];
		}

		return result;
	}

	std::vector<std::string> splitTags(const std::string& tags, char delimiter)
	{
		std::vector<std::string> result;
		if (tags.empty()) {
			return result;
		}

		std::stringstream ss(tags);
		std::string tag;

		while (std::getline(ss, tag, delimiter)) {
			if (!tag.empty()) {
				result.push_back(tag);
			}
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