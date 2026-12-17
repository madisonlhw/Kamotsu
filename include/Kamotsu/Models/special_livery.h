#ifndef KAMOTSU_MODELS_SPECIAL_LIVERY_H
#define KAMOTSU_MODELS_SPECIAL_LIVERY_H

#include <optional>
#include <vector>

#include <Kamotsu/definition.h>
#include <Kamotsu/helpers.h>
#include <Kamotsu/Models/kamotsu_model.h>

namespace kamotsu::models
{
    class SpecialLivery : public KamotsuModel
    {
    public:
        SpecialLivery() = default;
        SpecialLivery(std::int64_t airlineId, std::string liveryName);
        ~SpecialLivery() override = default;

        std::int64_t getId() const;
        std::int64_t getAirlineId() const;
        std::string getLiveryName() const;

        void setId(std::int64_t id);
        void setAirlineId(std::int64_t airlineId);
        void setLiveryName(std::string liveryName);

        bool remove(sqlite3 *db, std::int64_t id) override;
        bool save(sqlite3 *db) override;

        static std::optional<SpecialLivery> findById(sqlite3 *db, std::int64_t id);
        static std::vector<SpecialLivery> findByAirlineId(sqlite3 *db, std::int64_t id);

    private:
        void mapFromRow(sqlite3_stmt *stmt, const std::unordered_map<std::string, int> &colMap) override;

        std::int64_t _id{0};
        std::int64_t _airlineId{0};
        std::string _liveryName;
    };
}

#endif // KAMOTSU_MODELS_SPECIAL_LIVERY_H