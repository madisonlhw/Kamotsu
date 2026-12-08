#ifndef KAMOTSU_MODELS_TYPE_CODE_H
#define KAMOTSU_MODELS_TYPE_CODE_H

#include <string>
#include <unordered_map>
#include <vector>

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

		const std::string getIcaoCode();
		const std::string getManufacturer();
		const std::string getModel();
		const std::vector<std::string> getTags();

		void setIcaoCode(const std::string& icao);
		void setManufacturer(const std::string& mfg);
		void setModel(const std::string& mdl);
		void setTags(const std::vector<std::string>& tgs);

		bool findByIcaoCode(sqlite3* db, const std::string icao);

		static bool findAllByType(sqlite3* db, SearchType queryType, const std::string& query, std::vector<TypeCode>& typeCodes);

	private:
		std::string icaoCode;
		std::string manufacturer;
		std::string model;
		std::vector<std::string> tags;
	};
}

#endif // !KAMOTSU_MODELS_TYPE_CODE_H
