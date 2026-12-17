#ifndef KAMOTSU_MODELS_TYPE_CODE_H
#define KAMOTSU_MODELS_TYPE_CODE_H

#include <optional>
#include <vector>

#include <Kamotsu/definition.h>
#include <Kamotsu/helpers.h>
#include <Kamotsu/Models/kamotsu_model.h>

namespace kamotsu::models
{
    class TypeCode : public KamotsuModel
    {
    public:
        enum class SearchType
        {
            ICAO,
            MANUFACTURER,
            MODEL
        };

        TypeCode() = default;
        TypeCode(std::string icao, std::string manufacturer, std::string model, std::vector<std::string> tags);
        ~TypeCode() override = default;

        std::int64_t getId() const;
        std::string getIcao() const;
        std::string getManufacturer() const;
        std::string getModel() const;
        std::vector<std::string> getTags() const;

        void setId(std::int64_t id);
        void setIcao(std::string icao);
        void setManufacturer(std::string manufacturer);
        void setModel(std::string model);
        void setTags(std::vector<std::string> tags);

        bool remove(sqlite3 *db, std::int64_t id) override;
        bool save(sqlite3 *db) override;

        static std::optional<TypeCode> findById(sqlite3 *db, std::int64_t id);
        static std::vector<TypeCode> search(sqlite3 *db, SearchType searchType, const std::string &query);

    private:
        void mapFromRow(sqlite3_stmt *stmt, const std::unordered_map<std::string, int> &colMap) override;

        std::int64_t _id{0};
        std::string _icao;
        std::string _manufacturer;
        std::string _model;
        std::vector<std::string> _tags;
    };
}

#endif // KAMOTSU_MODELS_TYPE_CODE_H