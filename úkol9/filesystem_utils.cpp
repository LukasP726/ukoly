module filesystem_utils;

import <filesystem>;
import <regex>;
import <string>;
import <vector>;

using namespace std;

vector<string>
Find_Files_With_Extension(const string& dir, const string& ext)
{
    vector<string> result;

    namespace fs = std::filesystem;
    fs::path p(dir);

    if (!fs::exists(p) || !fs::is_directory(p))
        return result;

    for (const auto& entry : fs::directory_iterator(p))
    {
        if (!entry.is_regular_file())
            continue;

        if (entry.path().extension() == ext)
            result.push_back(entry.path().string());
    }

    return result;
}

vector<string>
Find_Files_Containing(const string& dir, const string& regex_pattern)
{
    vector<string> result;

    namespace fs = std::filesystem;
    fs::path p(dir);

    if (!fs::exists(p) || !fs::is_directory(p))
        return result;

    std::regex re(regex_pattern);

    for (const auto& entry : fs::directory_iterator(p))
    {
        if (!entry.is_regular_file())
            continue;

        const string filename = entry.path().filename().string();

        if (std::regex_match(filename, re))
            result.push_back(entry.path().string());
    }

    return result;
}
