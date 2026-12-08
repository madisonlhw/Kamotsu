#ifndef KAMOTSU_HELPERS_TAGS_H
#define KAMOTSU_HELPERS_TAGS_H

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace kamotsu::helpers {
	std::string joinTags(const std::vector<std::string>& tags, char delimiter = ',');
	std::vector<std::string> splitTags(const std::string& tags, char delimiter = ',');
}

#endif // KAMOTSU_HELPERS_TAGS_H