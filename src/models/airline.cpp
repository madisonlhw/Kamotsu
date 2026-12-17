#include <Kamotsu/Models/airline.h>
#include <utility>

namespace kamotsu::models
{
    Airline::Airline(std::string iata, std::string icao, std::string name, std::string callsign, std::string country, bool active, std::vector<std::string> tags)
    {
        this->_iata = iata;
        this->_icao = icao;
        this->_name = name;
        this->_callsign = callsign;
        this->_country = country;
        this->_active = active;
        this->_tags = tags;
    }

    std::int64_t Airline::getId() const
    {
        return this->_id;
    }

    std::string Airline::getIata() const
    {
        return this->_iata;
    }

    std::string Airline::getIcao() const
    {
        return this->_icao;
    }

    std::string Airline::getName() const
    {
        return this->_name;
    }

    std::string Airline::getCallsign() const
    {
        return this->_callsign;
    }

    std::string Airline::getCountry() const
    {
        return this->_country;
    }

    bool Airline::getActive() const
    {
        return this->_active;
    }

    std::vector<std::string> Airline::getTags() const
    {
        return this->_tags;
    }

    void Airline::setId(std::int64_t id)
    {
        this->_id = id;
    }

    void Airline::setIata(std::string iata)
    {
        this->_iata = iata;
    }

    void Airline::setIcao(std::string icao)
    {
        this->_icao = icao;
    }

    void Airline::setName(std::string name)
    {
        this->_name = name;
    }

    void Airline::setCallsign(std::string callsign)
    {
        this->_callsign = callsign;
    }

    void Airline::setCountry(std::string country)
    {
        this->_country = country;
    }

    void Airline::setActive(bool active)
    {
        this->_active = active;
    }

    void Airline::setTags(std::vector<std::string> tags)
    {
        this->_tags = tags;
    }

    bool Airline::remove(sqlite3 *db, std::int64_t id)
    {
        const bool removed = executeDeleteById(db, id, KM_DELETE_BY_ID_QUERY(airlines));

        if (removed && id == _id)
        {
            *this = Airline{};
        }

        return removed;
    }

    bool Airline::save(sqlite3 *db)
    {
        KM_CHECK_SQLITE_POINTER;

        const bool isNew = (this->_id <= 0);
        const char *sql = isNew
                              ? "INSERT INTO airlines (iata, icao, name, callsign, country, active, tags) VALUES (?, ?, ?, ?, ?, ?, ?);"
                              : "UPDATE airlines SET iata = ?, icao = ?, name = ?, callsign = ?, country = ?, active = ?, tags = ? WHERE id = ?;";

        sqlite3_stmt *stmt;
        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        std::string joinedTags = kamotsu::joinTags(this->_tags, ',');

        if (
            sqlite3_bind_text(statement.get(), 1, this->_iata.c_str(), static_cast<int>(this->_iata.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
            sqlite3_bind_text(statement.get(), 2, this->_icao.c_str(), static_cast<int>(this->_icao.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
            sqlite3_bind_text(statement.get(), 3, this->_name.c_str(), static_cast<int>(this->_name.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
            sqlite3_bind_text(statement.get(), 4, this->_callsign.c_str(), static_cast<int>(this->_callsign.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
            sqlite3_bind_text(statement.get(), 5, this->_country.c_str(), static_cast<int>(this->_country.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
            sqlite3_bind_int64(statement.get(), 6, this->_active) ||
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

    std::optional<Airline> Airline::findById(sqlite3 *db, std::int64_t id)
    {
        KM_CHECK_SQLITE_POINTER;

        const char *sql = "SELECT id, iata, icao, name, callsign, country, active, tags FROM airlines WHERE id = ? LIMIT 1;";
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
            Airline al;
            al.mapFromRow(statement.get(), colMap);
            return al;
        }

        KM_CHECK_SQLITE_DONE;
        return std::nullopt;
    }

    std::vector<Airline> Airline::search(sqlite3 *db, SearchType searchType, const std::string &query)
    {
        KM_CHECK_SQLITE_POINTER;

        const char *sql = nullptr;
        switch (searchType)
        {
        case SearchType::IATA:
            sql = "SELECT id, iata, icao, name, callsign, country, active, tags "
                  "FROM airlines WHERE iata = ? ORDER BY id;";
            break;

        case SearchType::ICAO:
            sql = "SELECT id, iata, icao, name, callsign, country, active, tags "
                  "FROM airlines WHERE icao = ? ORDER BY id;";
            break;

        case SearchType::NAME:
            sql = "SELECT id, iata, icao, name, callsign, country, active, tags "
                  "FROM airlines WHERE name LIKE '%' || ? || '%' ORDER BY id;";
            break;

        case SearchType::CALLSIGN:
            sql = "SELECT id, iata, icao, name, callsign, country, active, tags "
                  "FROM airlines WHERE callsign LIKE '%' || ? || '%' ORDER BY id;";
            break;

        case SearchType::ACTIVE:
            sql = "SELECT id, iata, icao, name, callsign, country, active, tags "
                  "FROM airlines WHERE active = ? ORDER BY id;";
            break;

        default:
            throw std::invalid_argument("Invalid airline search type.");
        }

        sqlite3_stmt *stmt = nullptr;
        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        if (searchType == SearchType::ACTIVE)
        {
            if (query != "0" && query != "1")
            {
                throw std::invalid_argument("ACTIVE search query must be '0' or '1'.");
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

        std::vector<Airline> results;
        int rc;
        while ((rc = sqlite3_step(statement.get())) == SQLITE_ROW)
        {
            Airline al;
            al.mapFromRow(statement.get(), colMap);
            results.push_back(std::move(al));
        }

        KM_CHECK_SQLITE_DONE;
        return results;
    }

    void Airline::mapFromRow(sqlite3_stmt *stmt, const std::unordered_map<std::string, int> &colMap)
    {
        this->_id = sqlite3_column_int64(stmt, colMap.at("id"));
        this->_iata = kamotsu::getColumnString(stmt, colMap.at("iata"));
        this->_icao = kamotsu::getColumnString(stmt, colMap.at("icao"));
        this->_name = kamotsu::getColumnString(stmt, colMap.at("name"));
        this->_callsign = kamotsu::getColumnString(stmt, colMap.at("callsign"));
        this->_country = kamotsu::getColumnString(stmt, colMap.at("country"));
        this->_active = sqlite3_column_int64(stmt, colMap.at("active"));

        std::string rawTags = kamotsu::getColumnString(stmt, colMap.at("tags"));
        this->_tags = kamotsu::splitTags(rawTags, ',');
    }
}