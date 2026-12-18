#include <Kamotsu/Models/spotting_location.h>
#include <utility>

namespace kamotsu::models
{
    SpottingLocation::SpottingLocation(std::int64_t airportId, std::string locationName, float latitude, float longitude)
    {
        this->_airportId = airportId;
        this->_locationName = locationName;
        this->_latitude = latitude;
        this->_longitude = longitude;
    }

    std::int64_t SpottingLocation::getId() const
    {
        return this->_id;
    }

    std::int64_t SpottingLocation::getAirportId() const
    {
        return this->_airportId;
    }

    std::string SpottingLocation::getLocationName() const
    {
        return this->_locationName;
    }

    float SpottingLocation::getLatitude() const
    {
        return this->_latitude;
    }

    float SpottingLocation::getLongitude() const
    {
        return this->_longitude;
    }

    void SpottingLocation::setId(std::int64_t id)
    {
        this->_id = id;
    }

    void SpottingLocation::setAirportId(std::int64_t airportId)
    {
        this->_airportId = airportId;
    }

    void SpottingLocation::setLocationName(std::string locationName)
    {
        this->_locationName = locationName;
    }

    void SpottingLocation::setLatitude(float latitude)
    {
        this->_latitude = latitude;
    }

    void SpottingLocation::setLongitude(float longitude)
    {
        this->_longitude = longitude;
    }

    bool SpottingLocation::remove(sqlite3 *db, std::int64_t id)
    {
        const bool removed = executeDeleteById(db, id, KM_DELETE_BY_ID_QUERY(spotting_locations));

        if (removed && id == _id)
        {
            *this = SpottingLocation{};
        }

        return removed;
    }

    bool SpottingLocation::save(sqlite3 *db)
    {
        KM_CHECK_SQLITE_POINTER;

        const bool isNew = (this->_id <= 0);
        const char *sql = isNew
                              ? "INSERT INTO spotting_locations (airport_id, location_name, latitude, longitude) VALUES (?, ?, ?, ?);"
                              : "UPDATE spotting_locations SET airport_id = ?, location_name = ?, latitude = ?, longitude = ? WHERE id = ?;";

        sqlite3_stmt *stmt;
        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        if (
            sqlite3_bind_int64(statement.get(), 1, this->_airportId) != SQLITE_OK ||
            sqlite3_bind_text(statement.get(), 2, this->_locationName.c_str(), static_cast<int>(this->_locationName.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
            sqlite3_bind_double(statement.get(), 3, this->_latitude) != SQLITE_OK ||
            sqlite3_bind_double(statement.get(), 4, this->_longitude) != SQLITE_OK)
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

    std::optional<SpottingLocation> SpottingLocation::findById(sqlite3 *db, std::int64_t id)
    {
        KM_CHECK_SQLITE_POINTER;

        const char *sql = "SELECT id, airport_id, location_name, latitude, longitude FROM spotting_locations WHERE id = ? LIMIT 1;";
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
            SpottingLocation sl;
            sl.mapFromRow(statement.get(), colMap);
            return sl;
        }

        KM_CHECK_SQLITE_DONE;
        return std::nullopt;
    }

    std::vector<SpottingLocation> SpottingLocation::findByAirportId(sqlite3 *db, std::int64_t id)
    {
        KM_CHECK_SQLITE_POINTER;

        const char *sql = "SELECT id, airport_id, location_name, latitude, longitude FROM spotting_locations WHERE airport_id = ?;";
        sqlite3_stmt *stmt = nullptr;
        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        if (sqlite3_bind_int64(statement.get(), 1, id) != SQLITE_OK)
        {
            throw KM_SQLITE_ERROR_BIND;
        }

        KM_COLUMN_MAP;

        std::vector<SpottingLocation> results;
        int rc;
        while ((rc = sqlite3_step(statement.get())) == SQLITE_ROW)
        {
            SpottingLocation sl;
            sl.mapFromRow(statement.get(), colMap);
            results.push_back(std::move(sl));
        }

        KM_CHECK_SQLITE_DONE;
        return results;
    }

    void SpottingLocation::mapFromRow(sqlite3_stmt *stmt, const std::unordered_map<std::string, int> &colMap)
    {
        this->_id = sqlite3_column_int64(stmt, colMap.at("id"));
        this->_airportId = sqlite3_column_int64(stmt, colMap.at("airport_id"));
        this->_locationName = kamotsu::getColumnString(stmt, colMap.at("location_name"));
        this->_latitude = sqlite3_column_double(stmt, colMap.at("latitude"));
        this->_longitude = sqlite3_column_double(stmt, colMap.at("longitude"));
    }
}