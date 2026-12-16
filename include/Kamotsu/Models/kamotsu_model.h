#ifndef KAMOTSU_MODELS_BASE_H
#define KAMOTSU_MODELS_BASE_H

#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>

#include <sqlite3.h>

namespace kamotsu::models
{
    class KamotsuModel
    {
    public:
        virtual ~KamotsuModel() = default;

        virtual bool remove(sqlite3 *db, std::int64_t id) = 0;
        virtual bool save(sqlite3 *db) = 0;

    private:
        virtual void mapFromRow(sqlite3_stmt *stmt, const std::unordered_map<std::string, int> &colMap) = 0;

    protected:
        static bool executeDeleteById(sqlite3 *db, std::int64_t id, const char *sql)
        {
            if (!db)
            {
                throw std::invalid_argument("Database connection pointer is null.");
            }
            if (!sql || *sql == '\0')
            {
                throw std::invalid_argument("Delete SQL must not be empty.");
            }
            if (id <= 0)
            {
                return false;
            }

            sqlite3_stmt *rawStatement = nullptr;
            const int prepareRc =
                sqlite3_prepare_v2(db, sql, -1, &rawStatement, nullptr);

            std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)> statement(
                rawStatement, &sqlite3_finalize);

            if (prepareRc != SQLITE_OK)
            {
                throw std::runtime_error(
                    std::string("SQLite3 Prepare Error: ") + sqlite3_errmsg(db));
            }

            if (sqlite3_bind_int64(statement.get(), 1, id) != SQLITE_OK)
            {
                throw std::runtime_error(
                    std::string("SQLite3 Bind Error: ") + sqlite3_errmsg(db));
            }

            const int rc = sqlite3_step(statement.get());
            if (rc != SQLITE_DONE)
            {
                throw std::runtime_error(
                    std::string("SQLite3 Step Error: ") + sqlite3_errmsg(db));
            }

            return sqlite3_changes(db) > 0;
        }
    };
}

#endif // KAMOTSU_MODELS_BASE_H