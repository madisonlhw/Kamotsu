#ifndef KAMOTSU_MODELS_TYPE_CODE_H
#define KAMOTSU_MODELS_TYPE_CODE_H

#include <string>
#include <unordered_map>
#include <vector>

#include <Kamotsu/Helpers/column_string.h>
#include <Kamotsu/Helpers/tags.h>
#include <sqlite3.h>

namespace kamotsu::models {
	class TypeCode {
	public:
		TypeCode() = default;
		TypeCode(std::string icao, std::string mfg, std::string mdl, std::vector<std::string> tgs);

		std::string getIcaoCode();
		std::string getManufacturer();
		std::string getModel();
		std::vector<std::string> getTags();

		void setIcaoCode(const std::string& icao);
		void setManufacturer(const std::string& mfg);
		void setModel(const std::string& mdl);
		void setTags(const std::vector<std::string>& tgs);

		bool findByIcaoCode(sqlite3* db, std::string icao);

	private:
		std::string icaoCode;
		std::string manufacturer;
		std::string model;
		std::vector<std::string> tags;
	};
}

#endif // !KAMOTSU_MODELS_TYPE_CODE_H
