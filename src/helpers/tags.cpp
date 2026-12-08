#include <Kamotsu/Helpers/tags.h>

namespace kamotsu::helpers {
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