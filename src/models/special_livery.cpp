#include <Kamotsu/Models/special_livery.h>
#include <utility>

namespace kamotsu::models
{
    SpecialLivery::SpecialLivery(std::int64_t airlineId, std::string liveryName)
    {
        this->_airlineId = airlineId;
        this->_liveryName = liveryName;
    }

    std::int64_t SpecialLivery::getId() const
    {
        return this->_id;
    }

    std::int64_t SpecialLivery::getAirlineId() const
    {
        return this->_airlineId;
    }

    std::string SpecialLivery::getLiveryName() const
    {
        return this->_liveryName;
    }

    void SpecialLivery::setId(std::int64_t id)
    {
        this->_id = id;
    }

    void SpecialLivery::setAirlineId(std::int64_t airlineId)
    {
        this->_airlineId = airlineId;
    }

    void SpecialLivery::setLiveryName(std::string liveryName)
    {
        this->_liveryName = liveryName;
    }

    bool SpecialLivery::remove(sqlite3 *db, std::int64_t id)
    {
        const bool removed = executeDeleteById(db, id, KM_DELETE_BY_ID_QUERY(special_liveries));

        if (removed && id == _id)
        {
            *this = SpecialLivery{};
        }

        return removed;
    }

    bool SpecialLivery::save(sqlite3 *db)
    {
        KM_CHECK_SQLITE_POINTER;

        const bool isNew = (this->_id <= 0);
        const char *sql = isNew
                              ? "INSERT INTO special_liveries (airline_id, livery_name) VALUES (?, ?);"
                              : "UPDATE special_liveries SET airline_id = ?, livery_name = ? WHERE id = ?;";

        sqlite3_stmt *stmt;
        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        if (sqlite3_bind_int64(statement.get(), 1, this->_airlineId) != SQLITE_OK ||
            sqlite3_bind_text(statement.get(), 2, this->_liveryName.c_str(), static_cast<int>(this->_liveryName.size()), SQLITE_TRANSIENT) != SQLITE_OK)
        {
            throw KM_SQLITE_ERROR_BIND;
        }

        if (!isNew)
        {
            if (sqlite3_bind_int64(statement.get(), 3, this->_id) != SQLITE_OK)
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

    std::optional<SpecialLivery> SpecialLivery::findById(sqlite3 *db, std::int64_t id)
    {
        KM_CHECK_SQLITE_POINTER;

        const char *sql = "SELECT id, airline_id, livery_name FROM special_liveries WHERE id = ?;";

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
            SpecialLivery sl;
            sl.mapFromRow(statement.get(), colMap);
            return sl;
        }

        KM_CHECK_SQLITE_DONE;
        return std::nullopt;
    }

    std::vector<SpecialLivery> SpecialLivery::findByAirlineId(sqlite3 *db, std::int64_t id)
    {
        KM_CHECK_SQLITE_POINTER;

        const char *sql = "SELECT id, airline_id, livery_name FROM special_liveries WHERE airline_id = ?;";

        sqlite3_stmt *stmt = nullptr;
        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        if (sqlite3_bind_int64(statement.get(), 1, id) != SQLITE_OK)
        {
            throw KM_SQLITE_ERROR_BIND;
        }

        KM_COLUMN_MAP;

        std::vector<SpecialLivery> results;
        int rc;
        while ((rc = sqlite3_step(statement.get())) == SQLITE_ROW)
        {
            SpecialLivery sl;
            sl.mapFromRow(statement.get(), colMap);
            results.push_back(std::move(sl));
        }

        KM_CHECK_SQLITE_DONE;
        return results;
    }

    void SpecialLivery::mapFromRow(sqlite3_stmt *stmt, const std::unordered_map<std::string, int> &colMap)
    {
        this->_id = sqlite3_column_int64(stmt, colMap.at("id"));
        this->_airlineId = sqlite3_column_int64(stmt, colMap.at("airline_id"));
        this->_liveryName = kamotsu::getColumnString(stmt, colMap.at("livery_name"));
    }
}