#include <Kamotsu/Models/type_code_variant.h>
#include <utility>

namespace kamotsu::models
{
    TypeCodeVariant::TypeCodeVariant(std::int64_t typeCodeId, std::string variantName)
    {
        this->_typeCodeId = typeCodeId;
        this->_variantName = variantName;
    }

    std::int64_t TypeCodeVariant::getId() const
    {
        return this->_id;
    }

    std::int64_t TypeCodeVariant::getTypeCodeId() const
    {
        return this->_typeCodeId;
    }

    std::string TypeCodeVariant::getVariantName() const
    {
        return this->_variantName;
    }

    void TypeCodeVariant::setId(std::int64_t id)
    {
        this->_id = id;
    }

    void TypeCodeVariant::setTypeCodeId(std::int64_t typeCodeId)
    {
        this->_typeCodeId = typeCodeId;
    }

    void TypeCodeVariant::setVariantName(std::string variantName)
    {
        this->_variantName = variantName;
    }

    bool TypeCodeVariant::remove(sqlite3 *db, std::int64_t id)
    {
        const bool removed = executeDeleteById(db, id, KM_DELETE_BY_ID_QUERY(type_code_variants));

        if (removed && id == _id)
        {
            *this = TypeCodeVariant{};
        }

        return removed;
    }

    bool TypeCodeVariant::save(sqlite3 *db)
    {
        KM_CHECK_SQLITE_POINTER;

        const bool isNew = (this->_id <= 0);
        const char *sql = isNew
                              ? "INSERT INTO type_code_variants (type_code_id, variant_name) VALUES (?, ?);"
                              : "UPDATE type_code_variants SET type_code_id = ?, variant_name = ? WHERE id = ?;";

        sqlite3_stmt *stmt;
        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        if (sqlite3_bind_int64(statement.get(), 1, this->_typeCodeId) != SQLITE_OK ||
            sqlite3_bind_text(statement.get(), 2, this->_variantName.c_str(), static_cast<int>(this->_variantName.size()), SQLITE_TRANSIENT) != SQLITE_OK)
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

    std::optional<TypeCodeVariant> TypeCodeVariant::findById(sqlite3 *db, std::int64_t id)
    {
        KM_CHECK_SQLITE_POINTER;

        const char *sql = "SELECT id, type_code_id, variant_name FROM type_code_variants WHERE id = ? LIMIT 1;";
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
            TypeCodeVariant tv;
            tv.mapFromRow(statement.get(), colMap);
            return tv;
        }

        KM_CHECK_SQLITE_DONE;
        return std::nullopt;
    }

    std::vector<TypeCodeVariant> TypeCodeVariant::findByTypeCodeId(sqlite3 *db, std::int64_t id)
    {
        KM_CHECK_SQLITE_POINTER;

        const char *sql = "SELECT id, type_code_id, variant_name FROM type_code_variants WHERE type_code_id = ?;";

        sqlite3_stmt *stmt = nullptr;
        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        if (sqlite3_bind_int64(statement.get(), 1, id) != SQLITE_OK)
        {
            throw KM_SQLITE_ERROR_BIND;
        }

        KM_COLUMN_MAP;

        std::vector<TypeCodeVariant> results;
        int rc;
        while ((rc = sqlite3_step(statement.get())) == SQLITE_ROW)
        {
            TypeCodeVariant tv;
            tv.mapFromRow(statement.get(), colMap);
            results.push_back(std::move(tv));
        }

        KM_CHECK_SQLITE_DONE;

        return results;
    }

    void TypeCodeVariant::mapFromRow(sqlite3_stmt *stmt, const std::unordered_map<std::string, int> &colMap)
    {
        this->_id = sqlite3_column_int64(stmt, colMap.at("id"));
        this->_typeCodeId = sqlite3_column_int64(stmt, colMap.at("type_code_id"));
        this->_variantName = kamotsu::getColumnString(stmt, colMap.at("variant_name"));
    }
}