#include <Kamotsu/Models/type_code.h>

namespace kamotsu::models {
	TypeCode::TypeCode(std::string icao, std::string mfg, std::string mdl, std::vector<std::string> tgs)
	{
		icaoCode = icao;
		manufacturer = mfg;
		model = mdl;
		tags = tgs;
	}

	std::string TypeCode::getIcaoCode()
	{
		return icaoCode;
	}

	std::string TypeCode::getManufacturer()
	{
		return manufacturer;
	}

	std::string TypeCode::getModel()
	{
		return model;
	}

	std::vector<std::string> TypeCode::getTags()
	{
		return tags;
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

	bool TypeCode::findByIcaoCode(sqlite3* db, std::string icao)
	{
		if (!db) {
			throw std::invalid_argument("Database connection pointer is null.");
		}

		const char* sql = "SELECT icao_code, manufacturer, model, tags FROM type_codes WHERE icao_code = ? LIMIT 1;";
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
			this->icaoCode = helpers::getColumnString(statement.get(), colMap.at("icao_code"));
			this->manufacturer = helpers::getColumnString(statement.get(), colMap.at("manufacturer"));
			this->model = helpers::getColumnString(statement.get(), colMap.at("model"));

			std::string rawTags = helpers::getColumnString(statement.get(), colMap.at("tags"));
			this->tags = helpers::splitTags(rawTags, ',');
			return true;
		}

		if (rc != SQLITE_DONE) {
			throw std::runtime_error(std::string("SQLite3 Step Error: ") + sqlite3_errmsg(db));
		}

		return false;
	}
}