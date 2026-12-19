#include <Kamotsu/Models/airport.h>
#include <utility>

namespace kamotsu::models
{
    Airport::Airport(std::string iata, std::string icao, std::string name, std::string location, std::string country, bool visited, std::vector<std::string> tags)
    {
        this->_iata = iata;
        this->_icao = icao;
        this->_name = name;
        this->_location = location;
        this->_country = country;
        this->_visited = visited;
        this->_tags = tags;
    }

    std::int64_t Airport::getId() const
    {
        return this->_id;
    }

    std::string Airport::getIata() const
    {
        return this->_iata;
    }

    std::string Airport::getIcao() const
    {
        return this->_icao;
    }

    std::string Airport::getName() const
    {
        return this->_name;
    }

    std::string Airport::getLocation() const
    {
        return this->_location;
    }

    std::string Airport::getCountry() const
    {
        return this->_country;
    }

    bool Airport::getVisited() const
    {
        return this->_visited;
    }

    std::vector<std::string> Airport::getTags() const
    {
        return this->_tags;
    }

    void Airport::setId(std::int64_t id)
    {
        this->_id = id;
    }

    void Airport::setIata(std::string iata)
    {
        this->_iata = iata;
    }

    void Airport::setIcao(std::string icao)
    {
        this->_icao = icao;
    }

    void Airport::setName(std::string name)
    {
        this->_name = name;
    }

    void Airport::setLocation(std::string location)
    {
        this->_location = location;
    }

    void Airport::setCountry(std::string country)
    {
        this->_country = country;
    }

    void Airport::setVisited(bool visited)
    {
        this->_visited = visited;
    }

    void Airport::setTags(std::vector<std::string> tags)
    {
        this->_tags = tags;
    }

    bool Airport::remove(sqlite3 *db, std::int64_t id)
    {
        const bool removed = executeDeleteById(db, id, KM_DELETE_BY_ID_QUERY(airports));

        if (removed && id == _id)
        {
            *this = Airport{};
        }

        return removed;
    }

    bool Airport::save(sqlite3 *db)
    {
        KM_CHECK_SQLITE_POINTER;

        const bool isNew = (this->_id <= 0);
        const char *sql = isNew
                              ? "INSERT INTO airports (iata, icao, name, location, country, visited, tags) VALUES (?, ?, ?, ?, ?, ?, ?);"
                              : "UPDATE airports SET iata = ?, icao = ?, name = ?, location = ?, country = ?, visited = ?, tags = ? WHERE id = ?;";

        sqlite3_stmt *stmt;
        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        std::string joinedTags = kamotsu::joinTags(this->_tags, ',');

        if (
            sqlite3_bind_text(statement.get(), 1, this->_iata.c_str(), static_cast<int>(this->_iata.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
            sqlite3_bind_text(statement.get(), 2, this->_icao.c_str(), static_cast<int>(this->_icao.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
            sqlite3_bind_text(statement.get(), 3, this->_name.c_str(), static_cast<int>(this->_name.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
            sqlite3_bind_text(statement.get(), 4, this->_location.c_str(), static_cast<int>(this->_location.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
            sqlite3_bind_text(statement.get(), 5, this->_country.c_str(), static_cast<int>(this->_country.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
            sqlite3_bind_int64(statement.get(), 6, this->_visited) ||
            sqlite3_bind_text(statement.get(), 7, joinedTags.c_str(), static_cast<int>(joinedTags.size()), SQLITE_TRANSIENT) != SQLITE_OK)
        {
            throw KM_SQLITE_ERROR_BIND;
        }

        if (!isNew)
        {
            if (sqlite3_bind_int64(statement.get(), 8, this->_id) != SQLITE_OK)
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

    std::optional<Airport> Airport::findById(sqlite3 *db, std::int64_t id)
    {
        KM_CHECK_SQLITE_POINTER;

        const char *sql = "SELECT id, iata, icao, name, location, country, visited, tags FROM airports WHERE id = ? LIMIT 1;";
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
            Airport ap;
            ap.mapFromRow(statement.get(), colMap);
            return ap;
        }

        KM_CHECK_SQLITE_DONE;
        return std::nullopt;
    }

    std::vector<Airport> Airport::search(sqlite3 *db, SearchType searchType, const std::string &query)
    {
        KM_CHECK_SQLITE_POINTER;

        const char *sql = nullptr;
        switch (searchType)
        {
        case SearchType::IATA:
            sql = "SELECT id, iata, icao, name, location, country, visited, tags "
                  "FROM airports WHERE iata = ? ORDER BY id;";
            break;

        case SearchType::ICAO:
            sql = "SELECT id, iata, icao, name, location, country, visited, tags "
                  "FROM airports WHERE icao = ? ORDER BY id;";
            break;

        case SearchType::NAME:
            sql = "SELECT id, iata, icao, name, location, country, visited, tags "
                  "FROM airports WHERE name LIKE '%' || ? || '%' ORDER BY id;";
            break;

        case SearchType::LOCATION:
            sql = "SELECT id, iata, icao, name, location, country, visited, tags "
                  "FROM airports WHERE location LIKE '%' || ? || '%' ORDER BY id;";
            break;

        case SearchType::COUNTRY:
            sql = "SELECT id, iata, icao, name, location, country, visited, tags "
                  "FROM airports WHERE country = ? ORDER BY id;";
            break;

        case SearchType::VISITED:
            sql = "SELECT id, iata, icao, name, location, country, visited, tags "
                  "FROM airports WHERE visited = ? ORDER BY id;";
            break;

        default:
            throw std::invalid_argument("Invalid airport search type.");
        }

        sqlite3_stmt *stmt = nullptr;
        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        if (searchType == SearchType::VISITED)
        {
            if (query != "0" && query != "1")
            {
                throw std::invalid_argument("Visited search query must be '0' or '1'.");
            }

            if (sqlite3_bind_int(statement.get(), 1, query == "1") != SQLITE_OK)
            {
                throw KM_SQLITE_ERROR_BIND;
            }
        }
        else
        {
            if (sqlite3_bind_text(statement.get(), 1, query.c_str(), static_cast<int>(query.size()), SQLITE_TRANSIENT) != SQLITE_OK)
            {
                throw KM_SQLITE_ERROR_BIND;
            }
        }

        KM_COLUMN_MAP;

        std::vector<Airport> results;
        int rc;
        while ((rc = sqlite3_step(statement.get())) == SQLITE_ROW)
        {
            Airport ap;
            ap.mapFromRow(statement.get(), colMap);
            results.push_back(std::move(ap));
        }

        KM_CHECK_SQLITE_DONE;
        return results;
    }

    void Airport::mapFromRow(sqlite3_stmt *stmt, const std::unordered_map<std::string, int> &colMap)
    {
        this->_id = sqlite3_column_int64(stmt, colMap.at("id"));
        this->_iata = kamotsu::getColumnString(stmt, colMap.at("iata"));
        this->_icao = kamotsu::getColumnString(stmt, colMap.at("icao"));
        this->_name = kamotsu::getColumnString(stmt, colMap.at("name"));
        this->_location = kamotsu::getColumnString(stmt, colMap.at("location"));
        this->_country = kamotsu::getColumnString(stmt, colMap.at("country"));
        this->_visited = sqlite3_column_int64(stmt, colMap.at("visited"));

        std::string rawTags = kamotsu::getColumnString(stmt, colMap.at("tags"));
        this->_tags = kamotsu::splitTags(rawTags, ',');
    }
}