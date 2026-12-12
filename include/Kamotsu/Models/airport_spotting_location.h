#ifndef KAMOTSU_MODELS_AIRPORT_SPOTTING_LOCATION_H
#define KAMOTSU_MODELS_AIRPORT_SPOTTING_LOCATION_H

#include <cstdint>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

#include <Kamotsu/Helpers/helpers.h>
#include <Kamotsu/Models/model.h>

#include <sqlite3.h>

#define KM_AIRPORT_SPOTTING_LOCATION_QUERY(column) "SELECT id, airport_id, name, latitude, longitude, remarks FROM airport_spotting_locations WHERE " #column " LIKE ?;";

namespace kamotsu::models {
	class AirportSpottingLocation : public KamotsuModel {
	public:
		AirportSpottingLocation() = default;
		AirportSpottingLocation(std::int64_t airportId, std::string name, std::pair<double, double> coordinates, std::string remarks);
		~AirportSpottingLocation() override = default;

		std::int64_t getId();
		std::int64_t getAirportId();
		std::string getName();
		std::pair<double, double> getCoordinates();
		std::string getRemarks();

		void setId(std::int64_t id);
		void setAirportId(std::int64_t id);
		void setName(std::string name);
		void setCoordinates(std::pair<double, double> coordinates);
		void setRemarks(std::string remarks);

		bool findById(sqlite3* db, std::int64_t id) override;
		bool findByAirportId(sqlite3* db, std::int64_t id, std::vector<AirportSpottingLocation>& locations);
		bool removeById(sqlite3* db, std::int64_t id) override;
		bool save(sqlite3* db) override;

	private:
		void mapFromRow(sqlite3_stmt* stmt, const std::unordered_map<std::string, int>& colMap) override;

		std::int64_t id = -1;
		std::int64_t airportId = -1;
		std::string name;
		std::pair<double, double> coordinates;
		std::string remarks;
	};
}

#endif // !KAMOTSU_MODELS_AIRPORT_SPOTTING_LOCATION_H
