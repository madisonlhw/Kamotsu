#ifndef KAMOTSU_HELPERS_MODEL_H
#define KAMOTSU_HELPERS_MODEL_H

#include <cstdint>
#include <string>
#include <unordered_map>

#include <sqlite3.h>

namespace kamotsu::models {
	class KamotsuModel {
	public:
		virtual bool findById(sqlite3* db, std::int64_t id) = 0;
		virtual bool remove(sqlite3* db) = 0;
		virtual bool removeById(sqlite3* db, std::int64_t id) = 0;
		virtual bool save(sqlite3* db) = 0;

	private:
		virtual void mapFromRow(sqlite3_stmt* stmt, const std::unordered_map<std::string, int>& colMap) = 0;
	};
}

#endif // !KAMOTSU_HELPERS_MODEL_H
