#include <Kamotsu/helpers.h>

namespace kamotsu
{
    std::string getColumnString(sqlite3_stmt *stmt, const int colIndex)
    {
        const unsigned char *raw = sqlite3_column_text(stmt, colIndex);

        if (!raw)
        {
            return {};
        }

        int byteCount = sqlite3_column_bytes(stmt, colIndex);
        if (byteCount < 0)
        {
            return {};
        }
        return std::string(reinterpret_cast<const char *>(raw), static_cast<std::size_t>(byteCount));
    }

    std::string joinTags(const std::vector<std::string> &tags, const char delimiter)
    {
        std::string result;

        for (std::size_t i = 0; i < tags.size(); ++i)
        {
            if (i > 0)
            {
                result += delimiter;
            }

            result += '"';
            for (char character : tags[i])
            {
                if (character == '"')
                {
                    result += "\"\""; // Escape quotes.
                }
                else
                {
                    result += character;
                }
            }
            result += '"';
        }

        return result;
    }

    std::vector<std::string> splitTags(const std::string &tags, const char delimiter)
    {
        if (tags.empty())
        {
            return {};
        }

        std::vector<std::string> result;
        std::string tag;
        bool quoted = false;

        for (std::size_t i = 0; i < tags.size(); ++i)
        {
            const char character = tags[i];

            if (character == '"')
            {
                if (quoted && i + 1 < tags.size() && tags[i + 1] == '"')
                {
                    tag += '"';
                    ++i;
                }
                else
                {
                    quoted = !quoted;
                }
            }
            else if (character == delimiter && !quoted)
            {
                result.push_back(tag);
                tag.clear();
            }
            else
            {
                tag += character;
            }
        }

        if (quoted)
        {
            // The quote is malformed, so treat the remaining text literally.
            result.clear();
            tag.clear();

            for (const char character : tags)
            {
                if (character == delimiter)
                {
                    result.push_back(tag);
                    tag.clear();
                }
                else
                {
                    tag += character;
                }
            }
        }

        result.push_back(tag);
        return result;
    }

    void mapColumnNames(const std::unique_ptr<sqlite3_stmt, int (*)(sqlite3_stmt *pStmt)> &statement,
                        std::unordered_map<std::string, int> &colMap)
    {
        colMap.clear();
        const int colCount = sqlite3_column_count(statement.get());
        for (int i = 0; i < colCount; i++)
        {
            if (const char *name = sqlite3_column_name(statement.get(), i))
            {
                colMap[name] = i;
            }
        }
    }
}
