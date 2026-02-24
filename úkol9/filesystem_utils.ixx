export module filesystem_utils;

import <string>;
import <vector>;

export std::vector<std::string>
Find_Files_With_Extension(const std::string& dir, const std::string& ext);

export std::vector<std::string>
Find_Files_Containing(const std::string& dir, const std::string& regex_pattern);
