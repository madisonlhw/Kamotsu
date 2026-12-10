#ifndef KAMOTSU_MODELS_TYPE_VARIANT_H
#define KAMOTSU_MODELS_TYPE_VARIANT_H

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include <Kamotsu/Helpers/helpers.h>
#include <Kamotsu/Models/model.h>

#include <sqlite3.h>

#define KM_TYPE_VARIANT_QUERY(column) "SELECT id, type_code_id, name, tags FROM type_code_variants WHERE " #column " LIKE ?;";

namespace kamotsu::models {
	class TypeCodeVariant : public KamotsuModel {
	public:
		TypeCodeVariant() = default;
		TypeCodeVariant(std::int64_t typeCodeId, std::string name, std::vector<std::string> tags);
		~TypeCodeVariant() override = default;

		const std::int64_t getId();
		const std::int64_t getTypeCodeId();
		const std::string getName();
		const std::vector<std::string> getTags();

		void setId(std::int64_t id);
		void setTypeCodeId(std::int64_t id);
		void setName(std::string name);
		void setTags(std::vector<std::string> tags);

		bool findById(sqlite3* db, std::int64_t id) override;
		bool findByTypeCodeId(sqlite3* db, std::int64_t id, std::vector<TypeCodeVariant>& variants);
		bool removeById(sqlite3* db, std::int64_t id) override;
		bool save(sqlite3* db) override;

	private:
		void mapFromRow(sqlite3_stmt* stmt, const std::unordered_map<std::string, int>& colMap) override;

		std::int64_t id = -1;
		std::int64_t typeCodeId = -1;
		std::string name;
		std::vector<std::string> tags;
	};
}

#endif // !KAMOTSU_MODELS_TYPE_VARIANT_H
