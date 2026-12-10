#include <Kamotsu/Models/type_variant.h>
#include <Kamotsu/Helpers/helpers.h>

namespace kamotsu::models {
    TypeCodeVariant::TypeCodeVariant(std::int64_t typeCodeId, std::string name, std::vector<std::string> tags)
    {
        this->typeCodeId = typeCodeId;
        this->name = name;
        this->tags = tags;
    }

    const std::int64_t TypeCodeVariant::getId()
    {
        return this->id;
    }

    const std::int64_t TypeCodeVariant::getTypeCodeId()
    {
        return this->typeCodeId;
    }

    const std::string TypeCodeVariant::getName()
    {
        return this->name;
    }

    const std::vector<std::string> TypeCodeVariant::getTags()
    {
        return this->tags;
    }

    void TypeCodeVariant::setId(std::int64_t id)
    {
        this->id = id;
    }

    void TypeCodeVariant::setTypeCodeId(std::int64_t id)
    {
        this->typeCodeId = id;
    }

    void TypeCodeVariant::setName(std::string name)
    {
        this->name = name;
    }

    void TypeCodeVariant::setTags(std::vector<std::string> tags)
    {
        this->tags = tags;
    }

    bool TypeCodeVariant::findById(sqlite3* db, std::int64_t id)
    {
        KM_CHECK_SQLITE_POINTER;

        const char* sql = "SELECT id, type_code_id, name, tags FROM type_code_variants WHERE id = ? LIMIT 1;";
        sqlite3_stmt* stmt = nullptr;

        *this = TypeCodeVariant{};

        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        if (sqlite3_bind_int64(statement.get(), 1, id) != SQLITE_OK) {
            throw KM_SQLITE_ERROR_BIND;
        }

        std::unordered_map<std::string, int> colMap;
        helpers::mapColumnNames(statement, colMap);

        int rc = sqlite3_step(statement.get());
        if (rc == SQLITE_ROW) {
            this->mapFromRow(statement.get(), colMap);
            return true;
        }

        KM_CHECK_SQLITE_DONE;
        return false;
    }

    bool TypeCodeVariant::findByTypeCodeId(sqlite3* db, std::int64_t id, std::vector<TypeCodeVariant>& variants)
    {
        KM_CHECK_SQLITE_POINTER;
        variants.clear();

        const char* sql = "SELECT id, type_code_id, name, tags FROM type_code_variants WHERE type_code_id = ?;";
        sqlite3_stmt* stmt = nullptr;
        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        if (sqlite3_bind_int64(statement.get(), 1, id) != SQLITE_OK) {
            throw KM_SQLITE_ERROR_BIND;
        }

        std::unordered_map<std::string, int> colMap;
        helpers::mapColumnNames(statement, colMap);

        int rc = SQLITE_OK;
        while ((rc = sqlite3_step(statement.get())) == SQLITE_ROW) {
            TypeCodeVariant cv;
            cv.mapFromRow(statement.get(), colMap);
            variants.push_back(std::move(cv));
        }

        KM_CHECK_SQLITE_DONE;
        return !variants.empty();
    }

    bool TypeCodeVariant::removeById(sqlite3* db, std::int64_t id)
    {
        KM_CHECK_SQLITE_POINTER;

        if (id <= 0) {
            return false;
        }

        const char* sql = "DELETE FROM type_code_variants WHERE id = ?;";
        sqlite3_stmt* stmt = nullptr;

        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        if (sqlite3_bind_int64(statement.get(), 1, id) != SQLITE_OK) {
            throw KM_SQLITE_ERROR_BIND;
        }

        int rc = sqlite3_step(statement.get());
        KM_CHECK_SQLITE_DONE;

        const bool removed = sqlite3_changes(db) > 0;
        if (removed && id == this->id) {
            *this = TypeCodeVariant{};
        }
        return removed;
    }

    bool TypeCodeVariant::save(sqlite3* db)
    {
        KM_CHECK_SQLITE_POINTER;

        const bool isNew = (this->id <= 0);
        const char* sql = isNew
            ? "INSERT INTO type_code_variants (type_code_id, name, tags) VALUES (?, ?, ?);"
            : "UPDATE type_code_variants SET type_code_id = ?, name = ?, tags = ? WHERE id = ?;";

        sqlite3_stmt* stmt = nullptr;
        KM_SQLITE_PREPARE;
        KM_SQLITE_STATEMENT;

        std::string joinedTags = helpers::joinTags(this->tags, ',');
        if (sqlite3_bind_int64(statement.get(), 1, this->typeCodeId) != SQLITE_OK ||
            sqlite3_bind_text(statement.get(), 2, this->name.c_str(), static_cast<int>(this->name.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
            sqlite3_bind_text(statement.get(), 3, joinedTags.c_str(), static_cast<int>(joinedTags.size()), SQLITE_TRANSIENT) != SQLITE_OK) {
            throw KM_SQLITE_ERROR_BIND;
        }

        if (!isNew) {
            if (sqlite3_bind_int64(statement.get(), 4, this->id) != SQLITE_OK) {
                throw KM_SQLITE_ERROR_BIND;
            }
        }

        int rc = sqlite3_step(statement.get());
        KM_CHECK_SQLITE_DONE;

        if (isNew) {
            this->id = sqlite3_last_insert_rowid(db);
            return true;
        }

        return sqlite3_changes(db) == 1;
    }

    void TypeCodeVariant::mapFromRow(sqlite3_stmt* stmt, const std::unordered_map<std::string, int>& colMap)
    {
        this->id = sqlite3_column_int64(stmt, colMap.at("id"));
        this->typeCodeId = sqlite3_column_int64(stmt, colMap.at("type_code_id"));
        this->name = helpers::getColumnString(stmt, colMap.at("name"));

        std::string rawTags = helpers::getColumnString(stmt, colMap.at("tags"));
        this->tags = helpers::splitTags(rawTags, ',');
    }
}