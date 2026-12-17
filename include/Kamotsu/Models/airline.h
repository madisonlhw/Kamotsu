#ifndef KAMOTSU_MODELS_AIRLINE_H
#define KAMOTSU_MODELS_AIRLINE_H

#include <optional>
#include <vector>

#include <Kamotsu/definition.h>
#include <Kamotsu/helpers.h>
#include <Kamotsu/Models/kamotsu_model.h>

namespace kamotsu::models
{
    class Airline : public KamotsuModel
    {
    public:
        enum class SearchType
        {
            IATA,
            ICAO,
            NAME,
            CALLSIGN,
            ACTIVE
        };

        Airline() = default;
        Airline(std::string iata, std::string icao, std::string name, std::string callsign, std::string country, bool active, std::vector<std::string> tags);
        ~Airline() override = default;

        std::int64_t getId() const;
        std::string getIata() const;
        std::string getIcao() const;
        std::string getName() const;
        std::string getCallsign() const;
        std::string getCountry() const;
        bool getActive() const;
        std::vector<std::string> getTags() const;

        void setId(std::int64_t id);
        void setIata(std::string iata);
        void setIcao(std::string icao);
        void setName(std::string name);
        void setCallsign(std::string callsign);
        void setCountry(std::string country);
        void setActive(bool active);
        void setTags(std::vector<std::string> tags);

        bool remove(sqlite3 *db, std::int64_t id) override;
        bool save(sqlite3 *db) override;

        static std::optional<Airline> findById(sqlite3 *db, std::int64_t id);
        static std::vector<Airline> search(sqlite3 *db, SearchType searchType, const std::string &query);

    private:
        void mapFromRow(sqlite3_stmt *stmt, const std::unordered_map<std::string, int> &colMap) override;

        std::int64_t _id{0};
        std::string _iata;
        std::string _icao;
        std::string _name;
        std::string _callsign;
        std::string _country;
        bool _active{true};
        std::vector<std::string> _tags;
    };
}

#endif // KAMOTSU_MODELS_AIRLINE_H