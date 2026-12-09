#ifndef KAMOTSU_MODELS_TYPE_CODE_H
#define KAMOTSU_MODELS_TYPE_CODE_H

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include <Kamotsu/Helpers/helpers.h>

#include <sqlite3.h>

namespace kamotsu::models {
	class TypeCode {
	public:
		enum class SearchType {
			MANUFACTURER,
			MODEL
		};

		TypeCode() = default;
		TypeCode(std::string icao, std::string mfg, std::string mdl, std::vector<std::string> tgs);

		const std::int64_t getId();
		const std::string getIcaoCode();
		const std::string getManufacturer();
		const std::string getModel();
		const std::vector<std::string> getTags();

		void setId(std::int64_t id);
		void setIcaoCode(const std::string& icao);
		void setManufacturer(const std::string& mfg);
		void setModel(const std::string& mdl);
		void setTags(const std::vector<std::string>& tgs);

		bool findByIcao(sqlite3* db, const std::string icao);
		bool findById(sqlite3* db, std::int64_t id);
		bool remove(sqlite3* db);
		bool removeById(sqlite3* db, std::int64_t id);
		bool save(sqlite3* db);

		static bool findByColumn(sqlite3* db, SearchType queryType, const std::string& query, std::vector<TypeCode>& typeCodes);

	private:
		void mapFromRow(sqlite3_stmt* stmt, const std::unordered_map<std::string, int>& colMap);

		std::int64_t id = -1;
		std::string icaoCode;
		std::string manufacturer;
		std::string model;
		std::vector<std::string> tags;
	};
}

#endif // !KAMOTSU_MODELS_TYPE_CODE_H
