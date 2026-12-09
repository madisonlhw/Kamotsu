#include <Kamotsu/Models/type_code.h>
#include <Kamotsu/Helpers/helpers.h>

namespace kamotsu::models {
	TypeCode::TypeCode(std::string icao, std::string manufacturer, std::string model, std::vector<std::string> tags)
	{
		this->icao = icao;
		this->manufacturer = manufacturer;
		this->model = model;
		this->tags = tags;
	}

	const std::int64_t TypeCode::getId()
	{
		return this->id;
	}

	const std::string TypeCode::getIcao()
	{
		return this->icao;
	}

	const std::string TypeCode::getManufacturer()
	{
		return this->manufacturer;
	}

	const std::string TypeCode::getModel()
	{
		return this->model;
	}

	const std::vector<std::string> TypeCode::getTags()
	{
		return this->tags;
	}

	void TypeCode::setId(std::int64_t id)
	{
		this->id = id;
	}

	void TypeCode::setIcao(std::string icao)
	{
		this->icao = icao;
	}

	void TypeCode::setManufacturer(std::string manufacturer)
	{
		this->manufacturer = manufacturer;
	}

	void TypeCode::setModel(std::string model)
	{
		this->model = model;
	}

	void TypeCode::setTags(std::vector<std::string> tags)
	{
		this->tags = tags;
	}

	bool TypeCode::findById(sqlite3* db, std::int64_t id)
	{
		KM_CHECK_SQLITE_POINTER;

		const char* sql = "SELECT id, icao_code, manufacturer, model, tags FROM type_codes WHERE id = ? LIMIT 1;";
		sqlite3_stmt* stmt = nullptr;

		KM_SQLITE_PREPARE;
		KM_SQLITE_STATEMENT;

		if (sqlite3_bind_int64(statement.get(), 1, id) != SQLITE_OK) {
			throw std::runtime_error(std::string("SQLite3 Bind Error: ") + sqlite3_errmsg(db));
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

	bool TypeCode::removeById(sqlite3* db, std::int64_t id)
	{
		KM_CHECK_SQLITE_POINTER;

		if (id <= 0) {
			return false;
		}

		const char* sql = "DELETE FROM type_codes WHERE id = ?;";
		sqlite3_stmt* stmt = nullptr;

		KM_SQLITE_PREPARE;
		KM_SQLITE_STATEMENT;

		if (sqlite3_bind_int64(statement.get(), 1, id) != SQLITE_OK) {
			throw std::runtime_error(std::string("SQLite3 Bind Error: ") + sqlite3_errmsg(db));
		}

		int rc = sqlite3_step(statement.get());
		KM_CHECK_SQLITE_DONE;

		return sqlite3_changes(db) > 0;
	}

	bool TypeCode::save(sqlite3* db)
	{
		KM_CHECK_SQLITE_POINTER;

		const bool isNew = (this->id <= 0);
		const char* sql = isNew
			? "INSERT INTO type_codes (icao, manufacturer, model, tags) VALUES (?, ?, ?, ?);"
			: "UPDATE type_codes SET icao = ?, manufacturer = ?, model = ?, tags = ? WHERE id = ?;";

		sqlite3_stmt* stmt = nullptr;
		KM_SQLITE_PREPARE;
		KM_SQLITE_STATEMENT;

		std::string joinedTags = helpers::joinTags(this->tags, ',');

		if (sqlite3_bind_text(statement.get(), 1, this->icao.c_str(), -1, SQLITE_STATIC) != SQLITE_OK ||
			sqlite3_bind_text(statement.get(), 2, this->manufacturer.c_str(), -1, SQLITE_STATIC) != SQLITE_OK ||
			sqlite3_bind_text(statement.get(), 3, this->model.c_str(), -1, SQLITE_STATIC) != SQLITE_OK ||
			sqlite3_bind_text(statement.get(), 4, joinedTags.c_str(), -1, SQLITE_STATIC) != SQLITE_OK) {
			throw std::runtime_error(std::string("SQLite3 Bind Error: ") + sqlite3_errmsg(db));
		}

		if (!isNew) {
			if (sqlite3_bind_int64(statement.get(), 5, this->id) != SQLITE_OK) {
				throw std::runtime_error(std::string("SQLite3 Bind Error: ") + sqlite3_errmsg(db));
			}
		}

		int rc = sqlite3_step(statement.get());
		KM_CHECK_SQLITE_DONE;

		if (isNew) {
			this->id = sqlite3_last_insert_rowid(db);
			return true;
		}

		return sqlite3_changes(db) > 0;
	}

	bool TypeCode::findByColumn(sqlite3* db, SearchType queryType, const std::string& query, std::vector<TypeCode>& typeCodes)
	{
		KM_CHECK_SQLITE_POINTER;
		typeCodes.clear();

		const char* sql = "";
		switch (queryType) {
		case SearchType::ICAO:
			sql = KM_TYPE_CODE_QUERY(icao);

		case SearchType::MANUFACTURER:
			sql = KM_TYPE_CODE_QUERY(manufacturer);

		case SearchType::MODEL:
			sql = KM_TYPE_CODE_QUERY(model);
		}

		sqlite3_stmt* stmt = nullptr;
		KM_SQLITE_PREPARE;
		KM_SQLITE_STATEMENT;

		std::string searchPattern = "%" + query + "%";
		if (sqlite3_bind_text(statement.get(), 1, searchPattern.c_str(), -1, SQLITE_STATIC) != SQLITE_OK) {
			throw std::runtime_error(std::string("SQLite3 Bind Error: ") + sqlite3_errmsg(db));
		}

		std::unordered_map<std::string, int> colMap;
		helpers::mapColumnNames(statement, colMap);

		int rc = SQLITE_OK;
		while ((rc = sqlite3_step(statement.get())) == SQLITE_ROW) {
			TypeCode tc;
			tc.mapFromRow(statement.get(), colMap);
			typeCodes.push_back(std::move(tc));
		}

		KM_CHECK_SQLITE_DONE;
		return !typeCodes.empty();
	}

	void TypeCode::mapFromRow(sqlite3_stmt* stmt, const std::unordered_map<std::string, int>& colMap)
	{
		this->id = sqlite3_column_int64(stmt, colMap.at("id"));
		this->icao = helpers::getColumnString(stmt, colMap.at("icao"));
		this->manufacturer = helpers::getColumnString(stmt, colMap.at("manufacturer"));
		this->model = helpers::getColumnString(stmt, colMap.at("model"));

		std::string rawTags = helpers::getColumnString(stmt, colMap.at("tags"));
		this->tags = helpers::splitTags(rawTags, ',');
	}
}