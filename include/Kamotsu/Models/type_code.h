#ifndef KAMOTSU_MODELS_TYPE_CODE_H
#define KAMOTSU_MODELS_TYPE_CODE_H

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include <Kamotsu/Helpers/helpers.h>
#include <Kamotsu/Models/model.h>

#include <sqlite3.h>

#define KM_TYPE_CODE_QUERY(column) "SELECT id, icao, manufacturer, model, tags FROM type_codes WHERE " #column " LIKE ?;";

namespace kamotsu::models {
	class TypeCode : public KamotsuModel {
	public:
		enum class SearchType {
			ICAO,
			MANUFACTURER,
			MODEL
		};

		TypeCode() = default;
		TypeCode(std::string icao, std::string manufacturer, std::string model, std::vector<std::string> tags);
		~TypeCode() override = default;

		const std::int64_t getId();
		const std::string getIcao();
		const std::string getManufacturer();
		const std::string getModel();
		const std::vector<std::string> getTags();

		void setId(std::int64_t id);
		void setIcao(std::string icao);
		void setManufacturer(std::string manufacturer);
		void setModel(std::string model);
		void setTags(std::vector<std::string> tags);

		bool findById(sqlite3* db, std::int64_t id) override;
		bool removeById(sqlite3* db, std::int64_t id) override;
		bool save(sqlite3* db) override;

		static bool findByColumn(sqlite3* db, SearchType queryType, const std::string& query, std::vector<TypeCode>& typeCodes);
	private:
		void mapFromRow(sqlite3_stmt* stmt, const std::unordered_map<std::string, int>& colMap) override;

		std::int64_t id = -1;
		std::string icao;
		std::string manufacturer;
		std::string model;
		std::vector<std::string> tags;
	};
}

#endif // !KAMOTSU_MODELS_TYPE_CODE_H
