#include <Kamotsu/Helpers/tags.h>

namespace kamotsu::helpers {
	std::string joinTags(const std::vector<std::string>& tags, char delimiter)
	{
		std::string result;

		for (std::size_t i = 0; i < tags.size(); i++) {
			if (i > 0) {
				result += delimiter;
			}
			result += tags[i];
		}

		return result;
	}

	std::vector<std::string> splitTags(const std::string& tags, char delimiter)
	{
		std::vector<std::string> result;
		if (tags.empty()) {
			return result;
		}

		std::stringstream ss(tags);
		std::string tag;

		while (std::getline(ss, tag, delimiter)) {
			if (!tag.empty()) {
				result.push_back(tag);
			}
		}

		return result;
	}
}