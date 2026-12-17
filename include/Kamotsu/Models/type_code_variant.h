#ifndef KAMOTSU_MODELS_TYPE_CODE_VARIANT_H
#define KAMOTSU_MODELS_TYPE_CODE_VARIANT_H

#include <optional>
#include <vector>

#include <Kamotsu/definition.h>
#include <Kamotsu/helpers.h>
#include <Kamotsu/Models/kamotsu_model.h>

namespace kamotsu::models
{
    class TypeCodeVariant : public KamotsuModel
    {
    public:
        TypeCodeVariant() = default;
        TypeCodeVariant(std::int64_t typeCodeId, std::string variantName);
        ~TypeCodeVariant() override = default;

        std::int64_t getId() const;
        std::int64_t getTypeCodeId() const;
        std::string getVariantName() const;

        void setId(std::int64_t id);
        void setTypeCodeId(std::int64_t typeCodeId);
        void setVariantName(std::string variantName);

        bool remove(sqlite3 *db, std::int64_t id) override;
        bool save(sqlite3 *db) override;

        static std::optional<TypeCodeVariant> findById(sqlite3 *db, std::int64_t id);
        static std::vector<TypeCodeVariant> findByTypeCodeId(sqlite3 *db, std::int64_t id);

    private:
        void mapFromRow(sqlite3_stmt *stmt, const std::unordered_map<std::string, int> &colMap) override;

        std::int64_t _id{0};
        std::int64_t _typeCodeId{0};
        std::string _variantName;
    };
}

#endif // KAMOTSU_MODELS_TYPE_CODE_VARIANT_H