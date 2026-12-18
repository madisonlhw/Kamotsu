#ifndef KAMOTSU_MODELS_SPOTTING_LOCATION_H
#define KAMOTSU_MODELS_SPOTTING_LOCATION_H

#include <optional>
#include <vector>

#include <Kamotsu/definition.h>
#include <Kamotsu/helpers.h>
#include <Kamotsu/Models/kamotsu_model.h>

namespace kamotsu::models
{
    class SpottingLocation : public KamotsuModel
    {
    public:
        SpottingLocation() = default;
        SpottingLocation(std::int64_t airportId, std::string locationName, float latitude, float longitude);
        ~SpottingLocation() override = default;

        std::int64_t getId() const;
        std::int64_t getAirportId() const;
        std::string getLocationName() const;
        float getLatitude() const;
        float getLongitude() const;

        void setId(std::int64_t id);
        void setAirportId(std::int64_t airportId);
        void setLocationName(std::string locationName);
        void setLatitude(float latitude);
        void setLongitude(float longitude);

        bool remove(sqlite3 *db, std::int64_t id) override;
        bool save(sqlite3 *db) override;

        static std::optional<SpottingLocation> findById(sqlite3 *db, std::int64_t id);
        static std::vector<SpottingLocation> findByAirportId(sqlite3 *db, std::int64_t id);

    private:
        void mapFromRow(sqlite3_stmt *stmt, const std::unordered_map<std::string, int> &colMap) override;

        std::int64_t _id{0};
        std::int64_t _airportId{0};
        std::string _locationName;
        float _latitude{0.0f};
        float _longitude{0.0f};
    };
}

#endif // KAMOTSU_MODELS_SPOTTING_LOCATION_H