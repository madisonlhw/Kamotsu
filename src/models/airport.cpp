#include <Kamotsu/Models/airport.h>
#include <Kamotsu/Helpers/helpers.h>

namespace kamotsu::models {
	Airport::Airport(std::string iata, std::string icao, std::string name, std::string location, std::string country, std::vector<std::string> tags)
	{
		this->iata = iata;
		this->icao = icao;
		this->name = name;
		this->location = location;
		this->country = country;
		this->tags = tags;
	}

	std::int64_t Airport::getId() const
	{
		return this->id;
	}

	std::string Airport::getIata() const
	{
		return this->iata;
	}

	std::string Airport::getIcao() const
	{
		return this->icao;
	}

	std::string Airport::getName() const
	{
		return this->name;
	}

	std::string Airport::getLocation() const
	{
		return this->location;
	}

	std::string Airport::getCountry() const
	{
		return this->country;
	}

	std::vector<std::string> Airport::getTags() const
	{
		return this->tags;
	}

	void Airport::setId(std::int64_t id)
	{
		this->id = id;
	}

	void Airport::setIata(std::string iata)
	{
		this->iata = iata;
	}

	void Airport::setIcao(std::string icao)
	{
		this->icao = icao;
	}

	void Airport::setName(std::string name)
	{
		this->name = name;
	}

	void Airport::setLocation(std::string location)
	{
		this->location = location;
	}

	void Airport::setCountry(std::string country)
	{
		this->country = country;
	}

	void Airport::setTags(std::vector<std::string> tags)
	{
		this->tags = tags;
	}

	bool Airport::findByColumn(sqlite3* db, SearchType queryType, const std::string& query, std::vector<Airport>& airports)
	{
		KM_CHECK_SQLITE_POINTER;
		airports.clear();
		const char* sql = "";

		switch (queryType) {
		case SearchType::IATA:
			sql = KM_AIRPORT_QUERY(iata);
			break;

		case SearchType::ICAO:
			sql = KM_AIRPORT_QUERY(icao);
			break;

		case SearchType::NAME:
			sql = KM_AIRPORT_QUERY(name);
			break;

		case SearchType::LOCATION:
			sql = KM_AIRPORT_QUERY(location);
			break;

		case SearchType::COUNTRY:
			sql = KM_AIRPORT_QUERY(country);
			break;

		default:
			return false;
		}

		sqlite3_stmt* stmt = nullptr;
		KM_SQLITE_PREPARE;
		KM_SQLITE_STATEMENT;

		std::string searchPattern = "%" + query + "%";
		if (sqlite3_bind_text(statement.get(), 1, searchPattern.c_str(), -1, SQLITE_STATIC) != SQLITE_OK) {
			throw KM_SQLITE_ERROR_BIND;
		}

		std::unordered_map<std::string, int> colMap;
		helpers::mapColumnNames(statement, colMap);

		int rc = SQLITE_OK;
		while ((rc = sqlite3_step(statement.get())) == SQLITE_ROW) {
			Airport ap;
			ap.mapFromRow(statement.get(), colMap);
			airports.push_back(std::move(ap));
		}

		KM_CHECK_SQLITE_DONE;
		return !airports.empty();
	}

	bool Airport::findById(sqlite3* db, std::int64_t id)
	{
		KM_CHECK_SQLITE_POINTER;
		const char* sql = "SELECT id, iata, icao, name, location, country, tags FROM airports WHERE id = ? LIMIT 1;";
		sqlite3_stmt* stmt = nullptr;

		*this = Airport{};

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

	bool Airport::removeById(sqlite3* db, std::int64_t id)
	{
		KM_CHECK_SQLITE_POINTER;

		if (id <= 0) {
			return false;
		}

		const char* sql = "DELETE FROM airports WHERE id = ?;";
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
			*this = Airport{};
		}
		return removed;
	}

	bool Airport::save(sqlite3* db)
	{
		KM_CHECK_SQLITE_POINTER;

		const bool isNew = (this->id <= 0);
		const char* sql = isNew
			? "INSERT INTO airports (iata, icao, name, location, country, tags) VALUES (?, ?, ?, ?, ?, ?);"
			: "UPDATE airports SET iata = ?, icao = ?, name = ?, location = ?, country = ?, tags = ? WHERE id = ?;";

		sqlite3_stmt* stmt = nullptr;
		KM_SQLITE_PREPARE;
		KM_SQLITE_STATEMENT;

		std::string joinedTags = helpers::joinTags(this->tags, ',');

		if (sqlite3_bind_text(statement.get(), 1, this->iata.c_str(), static_cast<int>(this->iata.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
			sqlite3_bind_text(statement.get(), 2, this->icao.c_str(), static_cast<int>(this->icao.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
			sqlite3_bind_text(statement.get(), 3, this->name.c_str(), static_cast<int>(this->name.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
			sqlite3_bind_text(statement.get(), 4, this->location.c_str(), static_cast<int>(this->location.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
			sqlite3_bind_text(statement.get(), 5, this->country.c_str(), static_cast<int>(this->country.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
			sqlite3_bind_text(statement.get(), 6, joinedTags.c_str(), static_cast<int>(joinedTags.size()), SQLITE_TRANSIENT) != SQLITE_OK) {
			throw KM_SQLITE_ERROR_BIND;
		}

		if (!isNew) {
			if (sqlite3_bind_int64(statement.get(), 7, this->id) != SQLITE_OK) {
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

	void Airport::mapFromRow(sqlite3_stmt* stmt, const std::unordered_map<std::string, int>& colMap)
	{
		this->id = sqlite3_column_int64(stmt, colMap.at("id"));
		this->iata = helpers::getColumnString(stmt, colMap.at("iata"));
		this->icao = helpers::getColumnString(stmt, colMap.at("icao"));
		this->name = helpers::getColumnString(stmt, colMap.at("name"));
		this->location = helpers::getColumnString(stmt, colMap.at("location"));
		this->country = helpers::getColumnString(stmt, colMap.at("country"));
		
		std::string rawTags = helpers::getColumnString(stmt, colMap.at("tags"));
		this->tags = helpers::splitTags(rawTags, ',');
	}
}