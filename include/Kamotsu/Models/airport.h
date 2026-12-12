#ifndef KAMOTSU_MODELS_AIRPORT_H
#define KAMOTSU_MODELS_AIRPORT_H

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include <Kamotsu/Helpers/helpers.h>
#include <Kamotsu/Models/model.h>

#include <sqlite3.h>

#define KM_AIRPORT_QUERY(column) "SELECT id, iata, icao, name, location, country, tags FROM airports WHERE " #column " LIKE ?;";

namespace kamotsu::models {
	class Airport : public KamotsuModel {
	public:
		enum class SearchType {
			IATA,
			ICAO,
			NAME,
			LOCATION,
			COUNTRY
		};

		Airport() = default;
		Airport(std::string iata, std::string icao, std::string name, std::string location, std::string country, std::vector<std::string> tags);
		~Airport() override = default;

		std::int64_t getId() const;
		std::string getIata() const;
		std::string getIcao() const;
		std::string getName() const;
		std::string getLocation() const;
		std::string getCountry() const;
		std::vector<std::string> getTags() const;

		void setId(std::int64_t id);
		void setIata(std::string iata);
		void setIcao(std::string icao);
		void setName(std::string name);
		void setLocation(std::string location);
		void setCountry(std::string country);
		void setTags(std::vector<std::string> tags);

		static bool findByColumn(sqlite3* db, SearchType queryType, const std::string& query, std::vector<Airport>& airports);
		bool findById(sqlite3* db, std::int64_t id) override;
		bool removeById(sqlite3* db, std::int64_t id) override;
		bool save(sqlite3* db) override;

	private:
		void mapFromRow(sqlite3_stmt* stmt, const std::unordered_map<std::string, int>& colMap) override;

		std::int64_t id = -1;
		std::string iata;
		std::string icao;
		std::string name;
		std::string location;
		std::string country;
		std::vector<std::string> tags;
	};
}

#endif // !KAMOTSU_MODELS_AIRPORT_H
