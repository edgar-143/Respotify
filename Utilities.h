#pragma once
#include <string>
#include <vector>
#include "curl/curl.h"

class Utilities {
public:
    static size_t writeCallback(void* contents, size_t size, size_t nmemb, void* userp);
    static std::string base64Encode(const std::string &in);
    static std::string urlEncode(CURL* curl, const std::string &s);
    static std::string joinArtists(const std::vector<std::string>& artists);
    static int mapLevelToPopularity(int level);
    static std::string toLower(const std::string& str);
};
