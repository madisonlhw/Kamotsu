#include <Kamotsu/Models/type_code.h>
#include <utility>

namespace kamotsu::models
{
    std::int64_t TypeCode::getId() const
    {
        return this->_id;
    }

    std::string TypeCode::getIcao() const
    {
        return this->_icao;
    }

    std::string TypeCode::getManufacturer() const
    {
        return this->_manufacturer;
    }

    std::string TypeCode::getModel() const
    {
        return this->_model;
    }

    std::vector<std::string> TypeCode::getTags() const
    {
        return this->_tags;
    }

    void TypeCode::setId(std::int64_t id)
    {
        this->_id = id;
    }

    void TypeCode::setIcao(std::string icao)
    {
        this->_icao = icao;
    }

    void TypeCode::setManufacturer(std::string manufacturer)
    {
        this->_manufacturer = manufacturer;
    }

    void TypeCode::setModel(std::string model)
    {
        this->_model = model;
    }

    void TypeCode::setTags(std::vector<std::string> tags)
    {
        this->_tags = tags;
    }

    bool TypeCode::remove(sqlite3 *db, std::int64_t id)
    {
        KM_CHECK_SQLITE_POINTER;

        if (id <= 0)
        {
            return false;
        }

        const char *sql = KM_DELETE_BY_ID_QUERY(type_codes);
        sqlite3_stmt *stmt;

        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        if (sqlite3_bind_int64(statement.get(), 1, id) != SQLITE_OK)
        {
            throw KM_SQLITE_ERROR_BIND;
        }

        const int rc = sqlite3_step(statement.get());
        KM_CHECK_SQLITE_DONE;

        const bool removed = sqlite3_changes(db) > 0;
        if (removed && id == this->_id)
        {
            *this = TypeCode{};
        }

        return removed;
    }

    bool TypeCode::save(sqlite3 *db)
    {
        KM_CHECK_SQLITE_POINTER;

        const bool isNew = (this->_id <= 0);
        const char *sql = isNew
                              ? "INSERT INTO type_codes (icao, manufacturer, model, tags) VALUES (?, ?, ?, ?);"
                              : "UPDATE type_codes SET icao = ?, manufacturer = ?, model = ?, tags = ? WHERE id = ?;";

        sqlite3_stmt *stmt;
        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        std::string joinedTags = kamotsu::joinTags(this->_tags, ',');

        if (sqlite3_bind_text(statement.get(), 1, this->_icao.c_str(), static_cast<int>(this->_icao.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
            sqlite3_bind_text(statement.get(), 2, this->_manufacturer.c_str(), static_cast<int>(this->_manufacturer.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
            sqlite3_bind_text(statement.get(), 3, this->_model.c_str(), static_cast<int>(this->_model.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
            sqlite3_bind_text(statement.get(), 4, joinedTags.c_str(), static_cast<int>(joinedTags.size()), SQLITE_TRANSIENT) != SQLITE_OK)
        {
            throw KM_SQLITE_ERROR_BIND;
        }

        if (!isNew)
        {
            if (sqlite3_bind_int64(statement.get(), 5, this->_id) != SQLITE_OK)
            {
                throw KM_SQLITE_ERROR_BIND;
            }
        }

        int rc = sqlite3_step(statement.get());
        KM_CHECK_SQLITE_DONE;

        if (isNew)
        {
            this->_id = sqlite3_last_insert_rowid(db);
            return true;
        }

        return sqlite3_changes(db) == 1;
    }

    std::optional<TypeCode> TypeCode::findById(sqlite3 *db, std::int64_t id)
    {
        KM_CHECK_SQLITE_POINTER;

        const char *sql = "SELECT id, icao, manufacturer, model, tags FROM type_codes WHERE id = ? LIMIT 1;";
        sqlite3_stmt *stmt = nullptr;

        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        if (sqlite3_bind_int64(statement.get(), 1, id) != SQLITE_OK)
        {
            throw KM_SQLITE_ERROR_BIND;
        }

        KM_COLUMN_MAP;

        const int rc = sqlite3_step(statement.get());
        if (rc == SQLITE_ROW)
        {
            TypeCode tc;
            tc.mapFromRow(statement.get(), colMap);
            return tc;
        }

        KM_CHECK_SQLITE_DONE;
        return std::nullopt;
    }

    std::vector<TypeCode> TypeCode::search(sqlite3 *db, SearchType searchType, const std::string &query)
    {
        KM_CHECK_SQLITE_POINTER;

        const char *sql = nullptr;
        switch (searchType)
        {
        case SearchType::ICAO:
            sql = "SELECT id, icao, manufacturer, model, tags "
                  "FROM type_codes WHERE icao = ? ORDER BY id;";
            break;
        case SearchType::MANUFACTURER:
            sql = "SELECT id, icao, manufacturer, model, tags "
                  "FROM type_codes WHERE manufacturer LIKE '%' || ? || '%' ORDER BY id;";
            break;
        case SearchType::MODEL:
            sql = "SELECT id, icao, manufacturer, model, tags "
                  "FROM type_codes WHERE model LIKE '%' || ? || '%' ORDER BY id;";
            break;
        default:
            throw std::invalid_argument("Invalid TypeCode search type.");
        }

        sqlite3_stmt *stmt = nullptr;
        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        if (sqlite3_bind_text(statement.get(), 1, query.c_str(), static_cast<int>(query.size()), SQLITE_TRANSIENT) != SQLITE_OK)
        {
            throw KM_SQLITE_ERROR_BIND;
        }

        KM_COLUMN_MAP;

        std::vector<TypeCode> results;
        int rc;
        while ((rc = sqlite3_step(statement.get())) == SQLITE_ROW)
        {
            TypeCode tc;
            tc.mapFromRow(statement.get(), colMap);
            results.push_back(std::move(tc));
        }

        KM_CHECK_SQLITE_DONE;

        return results;
    }

    void TypeCode::mapFromRow(sqlite3_stmt *stmt, const std::unordered_map<std::string, int> &colMap)
    {
        this->_id = sqlite3_column_int64(stmt, colMap.at("id"));
        this->_icao = kamotsu::getColumnString(stmt, colMap.at("icao"));
        this->_manufacturer = kamotsu::getColumnString(stmt, colMap.at("manufacturer"));
        this->_model = kamotsu::getColumnString(stmt, colMap.at("model"));

        std::string rawTags = kamotsu::getColumnString(stmt, colMap.at("tags"));
        this->_tags = kamotsu::splitTags(rawTags, ',');
    }
}