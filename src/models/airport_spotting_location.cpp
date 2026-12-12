#include <Kamotsu/Models/airport_spotting_location.h>
#include <Kamotsu/Helpers/helpers.h>

namespace kamotsu::models {
	AirportSpottingLocation::AirportSpottingLocation(std::int64_t airportId, std::string name, std::pair<double, double> coordinates, std::string remarks)
	{
		this->airportId = airportId;
		this->name = name;
		this->coordinates = coordinates;
		this->remarks = remarks;
	}

	std::int64_t AirportSpottingLocation::getId()
	{
		return this->id;
	}

	std::int64_t AirportSpottingLocation::getAirportId()
	{
		return this->airportId;
	}

	std::string AirportSpottingLocation::getName()
	{
		return this->name;
	}

	std::pair<double, double> AirportSpottingLocation::getCoordinates()
	{
		return this->coordinates;
	}

	std::string AirportSpottingLocation::getRemarks()
	{
		return this->remarks;
	}

	void AirportSpottingLocation::setId(std::int64_t id)
	{
		this->id = id;
	}

	void AirportSpottingLocation::setAirportId(std::int64_t id)
	{
		this->airportId = id;
	}

	void AirportSpottingLocation::setName(std::string name)
	{
		this->name = name;
	}

	void AirportSpottingLocation::setCoordinates(std::pair<double, double> coordinates)
	{
		this->coordinates = coordinates;
	}

	void AirportSpottingLocation::setRemarks(std::string remarks)
	{
		this->remarks = remarks;
	}

	bool AirportSpottingLocation::findById(sqlite3* db, std::int64_t id)
	{
		KM_CHECK_SQLITE_POINTER;

		const char* sql = "SELECT id, airport_id, name, latitude, longitude, remarks FROM airport_spotting_locations WHERE id = ? LIMIT 1;";
		sqlite3_stmt* stmt = nullptr;

		*this = AirportSpottingLocation{};

		KM_SQLITE_PREPARE;
		KM_SQLITE_STATEMENT;

		if (sqlite3_bind_int64(statement.get(), 1, id) != SQLITE_OK) {
			throw KM_SQLITE_ERROR_BIND;
		}

		std::unordered_map<std::string, int> colMap;
		helpers::mapColumnNames(statement, colMap);

		int rc = sqlite3_step(statement.get());
		if (rc == SQLITE_ROW) {
			this->mapFromRow(statement.get(), colMap);
			return true;
		}

		KM_CHECK_SQLITE_DONE;
		return false;
	}

	bool AirportSpottingLocation::findByAirportId(sqlite3* db, std::int64_t id, std::vector<AirportSpottingLocation>& locations)
	{
		KM_CHECK_SQLITE_POINTER;
		locations.clear();

		const char* sql = "SELECT id, airport_id, name, latitude, longitude, remarks FROM airport_spotting_locations WHERE airport_id = ?;";
		sqlite3_stmt* stmt = nullptr;

		KM_SQLITE_PREPARE;
		KM_SQLITE_STATEMENT;

		if (sqlite3_bind_int64(statement.get(), 1, id) != SQLITE_OK) {
			throw KM_SQLITE_ERROR_BIND;
		}

		std::unordered_map<std::string, int> colMap;
		helpers::mapColumnNames(statement, colMap);

		int rc = SQLITE_OK;
		while ((rc = sqlite3_step(statement.get())) == SQLITE_ROW) {
			AirportSpottingLocation asl;
			asl.mapFromRow(statement.get(), colMap);
			locations.push_back(std::move(asl));
		}

		KM_CHECK_SQLITE_DONE;
		return !locations.empty();
	}

	bool AirportSpottingLocation::removeById(sqlite3* db, std::int64_t id)
	{
		KM_CHECK_SQLITE_POINTER;

		if (id <= 0) {
			return false;
		}

		const char* sql = "DELETE FROM airport_spotting_locations WHERE id = ?;";
		sqlite3_stmt* stmt = nullptr;

		KM_SQLITE_PREPARE;
		KM_SQLITE_STATEMENT;

		if (sqlite3_bind_int64(statement.get(), 1, id) != SQLITE_OK) {
			throw KM_SQLITE_ERROR_BIND;
		}

		int rc = sqlite3_step(statement.get());
		KM_CHECK_SQLITE_DONE;

		const bool removed = sqlite3_changes(db) > 0;
		if (removed && id == this->id) {
			*this = AirportSpottingLocation{};
		}
		return removed;
	}

	bool AirportSpottingLocation::save(sqlite3* db)
	{
		KM_CHECK_SQLITE_POINTER;

		const bool isNew = (this->id <= 0);
		const char* sql = isNew
			? "INSERT INTO airport_spotting_locations (airport_id, name, latitude, longitude, remarks) VALUES (?, ?, ?, ?, ?);"
			: "UPDATE airport_spotting_locations SET airport_id = ?, name = ?, latitude = ?, longitude = ?, remarks = ? WHERE id = ?;";

		sqlite3_stmt* stmt = nullptr;
		KM_SQLITE_PREPARE;
		KM_SQLITE_STATEMENT;

		if (sqlite3_bind_int64(statement.get(), 1, this->airportId) != SQLITE_OK ||
			sqlite3_bind_text(statement.get(), 2, this->name.c_str(), static_cast<int>(this->name.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
			sqlite3_bind_double(statement.get(), 3, this->coordinates.first) != SQLITE_OK ||
			sqlite3_bind_double(statement.get(), 4, this->coordinates.second) != SQLITE_OK ||
			sqlite3_bind_text(statement.get(), 5, this->remarks.c_str(), static_cast<int>(this->remarks.size()), SQLITE_TRANSIENT) != SQLITE_OK) {
			throw KM_SQLITE_ERROR_BIND;
		}

		if (!isNew) {
			if (sqlite3_bind_int64(statement.get(), 6, this->id) != SQLITE_OK) {
				throw KM_SQLITE_ERROR_BIND;
			}
		}

		int rc = sqlite3_step(statement.get());
		KM_CHECK_SQLITE_DONE;

		if (isNew) {
			this->id = sqlite3_last_insert_rowid(db);
			return true;
		}

		return sqlite3_changes(db) == 1;
	}

	void AirportSpottingLocation::mapFromRow(sqlite3_stmt* stmt, const std::unordered_map<std::string, int>& colMap)
	{
		this->id = sqlite3_column_int64(stmt, colMap.at("id"));
		this->airportId = sqlite3_column_int64(stmt, colMap.at("airport_id"));
		this->name = helpers::getColumnString(stmt, colMap.at("name"));
		this->coordinates.first = sqlite3_column_double(stmt, colMap.at("latitude"));
		this->coordinates.second = sqlite3_column_double(stmt, colMap.at("longitude"));
		this->remarks = helpers::getColumnString(stmt, colMap.at("remarks"));
	}
}