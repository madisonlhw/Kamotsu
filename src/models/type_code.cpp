#include <Kamotsu/Models/type_code.h>
#include <Kamotsu/Helpers/column_string.h>
#include <Kamotsu/Helpers/tags.h>

namespace kamotsu::models {
	TypeCode::TypeCode(std::string icao, std::string mfg, std::string mdl, std::vector<std::string> tgs)
	{
		icaoCode = icao;
		manufacturer = mfg;
		model = mdl;
		tags = tgs;
	}

	const std::int64_t TypeCode::getId()
	{
		return id;
	}

	const std::string TypeCode::getIcaoCode()
	{
		return icaoCode;
	}

	const std::string TypeCode::getManufacturer()
	{
		return manufacturer;
	}

	const std::string TypeCode::getModel()
	{
		return model;
	}

	const std::vector<std::string> TypeCode::getTags()
	{
		return tags;
	}

	void TypeCode::setId(std::int64_t id)
	{
		this->id = id;
	}

	void TypeCode::setIcaoCode(const std::string& icao)
	{
		icaoCode = icao;
	}

	void TypeCode::setManufacturer(const std::string& mfg)
	{
		manufacturer = mfg;
	}

	void TypeCode::setModel(const std::string& mdl)
	{
		model = mdl;
	}

	void TypeCode::setTags(const std::vector<std::string>& tgs)
	{
		tags = tgs;
	}

	bool TypeCode::findByIcao(sqlite3* db, const std::string icao)
	{
		if (!db) {
			throw std::invalid_argument("Database connection pointer is null.");
		}

		const char* sql = "SELECT id, icao_code, manufacturer, model, tags FROM type_codes WHERE icao_code = ? LIMIT 1;";
		sqlite3_stmt* stmt = nullptr;

		if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
			throw std::runtime_error(std::string("SQLite3 Prepare Error: ") + sqlite3_errmsg(db));
		}

		std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)> statement(stmt, &sqlite3_finalize);

		if (sqlite3_bind_text(statement.get(), 1, icao.c_str(), -1, SQLITE_STATIC) != SQLITE_OK) {
			throw std::runtime_error(std::string("SQLite3 Bind Error: ") + sqlite3_errmsg(db));
		}

		std::unordered_map<std::string, int> colMap;
		int colCount = sqlite3_column_count(statement.get());
		for (int i = 0; i < colCount; i++) {
			const char* name = sqlite3_column_name(statement.get(), i);
			if (name) {
				colMap[name] = i;
			}
		}

		int rc = sqlite3_step(statement.get());
		if (rc == SQLITE_ROW) {
			this->mapFromRow(statement.get(), colMap);
			return true;
		}

		if (rc != SQLITE_DONE) {
			throw std::runtime_error(std::string("SQLite3 Step Error: ") + sqlite3_errmsg(db));
		}

		return false;
	}

	bool TypeCode::findById(sqlite3* db, std::int64_t id)
	{
		if (!db) {
			throw std::invalid_argument("Database connection pointer is null.");
		}

		const char* sql = "SELECT id, icao_code, manufacturer, model, tags FROM type_codes WHERE icao_code = ? LIMIT 1;";
		sqlite3_stmt* stmt = nullptr;

		if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
			throw std::runtime_error(std::string("SQLite3 Prepare Error: ") + sqlite3_errmsg(db));
		}

		std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)> statement(stmt, &sqlite3_finalize);

		if (sqlite3_bind_int64(statement.get(), 1, id) != SQLITE_OK) {
			throw std::runtime_error(std::string("SQLite3 Bind Error: ") + sqlite3_errmsg(db));
		}

		std::unordered_map<std::string, int> colMap;
		int colCount = sqlite3_column_count(statement.get());
		for (int i = 0; i < colCount; i++) {
			const char* name = sqlite3_column_name(statement.get(), i);
			if (name) {
				colMap[name] = i;
			}
		}

		int rc = sqlite3_step(statement.get());
		if (rc == SQLITE_ROW) {
			this->mapFromRow(statement.get(), colMap);
			return true;
		}

		if (rc != SQLITE_DONE) {
			throw std::runtime_error(std::string("SQLite3 Step Error: ") + sqlite3_errmsg(db));
		}

		return false;
	}

	bool TypeCode::remove(sqlite3* db)
	{
		if (this->id < 0) {
			return false;
		}

		if (removeById(db, this->id)) {
			this->id = -1;
			return true;
		}

		return false;
	}

	bool TypeCode::removeById(sqlite3* db, std::int64_t id)
	{
		if (!db) {
			throw std::invalid_argument("Database connection pointer is null.");
		}

		if (id < 0) {
			return false;
		}

		const char* sql = "DELETE FROM type_codes WHERE id = ?;";
		sqlite3_stmt* stmt = nullptr;
		if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
			throw std::runtime_error(std::string("SQLite3 Prepare Error: ") + sqlite3_errmsg(db));
		}

		std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)> statement(stmt, &sqlite3_finalize);

		if (sqlite3_bind_int64(statement.get(), 1, id) != SQLITE_OK) {
			throw std::runtime_error(std::string("SQLite3 Bind Error: ") + sqlite3_errmsg(db));
		}

		int rc = sqlite3_step(statement.get());
		if (rc != SQLITE_DONE) {
			throw std::runtime_error(std::string("SQLite3 Step Error: ") + sqlite3_errmsg(db));
		}

		return sqlite3_changes(db) > 0;
	}

	bool TypeCode::save(sqlite3* db)
	{
		if (!db) {
			throw std::invalid_argument("Database connection pointer is null.");
		}

		const bool isNew = (this->id < 0);
		const char* sql = isNew
			? "INSERT INTO type_codes (icao_code, manufacturer, model, tags) VALUES (?, ?, ?, ?);"
			: "UPDATE type_codes SET icao_code = ?, manufacturer = ?, model = ?, tags = ? WHERE id = ?;";

		sqlite3_stmt* stmt = nullptr;
		if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
			throw std::runtime_error(std::string("SQLite3 Prepare Error: ") + sqlite3_errmsg(db));
		}

		std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)> statement(stmt, &sqlite3_finalize);

		std::string joinedTags = kamotsu::helpers::joinTags(this->tags, ',');

		if (sqlite3_bind_text(statement.get(), 1, this->icaoCode.c_str(), -1, SQLITE_STATIC) != SQLITE_OK ||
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
		if (rc != SQLITE_DONE) {
			throw std::runtime_error(std::string("SQLite3 Step Error: ") + sqlite3_errmsg(db));
		}

		if (isNew) {
			this->id = sqlite3_last_insert_rowid(db);
			return true;
		}

		return sqlite3_changes(db) > 0;
	}

	bool TypeCode::findByColumn(sqlite3* db, SearchType queryType, const std::string& query, std::vector<TypeCode>& typeCodes)
	{
		if (!db) {
			throw std::invalid_argument("Database connection pointer is null.");
		}

		typeCodes.clear();

		const char* sql = "";
		sqlite3_stmt* stmt = nullptr;

		if (queryType == SearchType::MANUFACTURER) {
			sql = "SELECT id, icao_code, manufacturer, model, tags FROM type_codes WHERE manufacturer LIKE ?;";
		}
		else if (queryType == SearchType::MODEL) {
			sql = "SELECT id, icao_code, manufacturer, model, tags FROM type_codes WHERE model LIKE ?;";
		}

		if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
			throw std::runtime_error(std::string("SQLite3 Prepare Error: ") + sqlite3_errmsg(db));
		}

		std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)> statement(stmt, &sqlite3_finalize);

		std::string searchPattern = "%" + query + "%";
		if (sqlite3_bind_text(statement.get(), 1, searchPattern.c_str(), -1, SQLITE_STATIC) != SQLITE_OK) {
			throw std::runtime_error(std::string("SQLite3 Bind Error: ") + sqlite3_errmsg(db));
		}

		std::unordered_map<std::string, int> colMap;
		int colCount = sqlite3_column_count(statement.get());
		for (int i = 0; i < colCount; i++) {
			const char* name = sqlite3_column_name(statement.get(), i);
			if (name) {
				colMap[name] = i;
			}
		}

		int rc = SQLITE_OK;
		while ((rc = sqlite3_step(statement.get())) == SQLITE_ROW) {
			TypeCode tc;
			tc.mapFromRow(statement.get(), colMap);
			typeCodes.push_back(std::move(tc));
		}

		if (rc != SQLITE_DONE) {
			throw std::runtime_error(std::string("SQLite3 Step Error: ") + sqlite3_errmsg(db));
		}

		return !typeCodes.empty();
	}

	void TypeCode::mapFromRow(sqlite3_stmt* stmt, const std::unordered_map<std::string, int>& colMap)
	{
		this->id = sqlite3_column_int64(stmt, colMap.at("id"));
		this->icaoCode = helpers::getColumnString(stmt, colMap.at("icao_code"));
		this->manufacturer = helpers::getColumnString(stmt, colMap.at("manufacturer"));
		this->model = helpers::getColumnString(stmt, colMap.at("model"));

		std::string rawTags = helpers::getColumnString(stmt, colMap.at("tags"));
		this->tags = helpers::splitTags(rawTags, ',');
	}
}