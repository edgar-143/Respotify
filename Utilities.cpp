#include "Utilities.h"
#include <algorithm>

size_t Utilities::writeCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

std::string Utilities::base64Encode(const std::string &in) {
    static const std::string b64_chars =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    int val = 0, valb = -6;
    for (unsigned char c : in) {
        val = (val << 8) + c;
        valb += 8;
        while (valb >= 0) {
            out.push_back(b64_chars[(val >> valb) & 0x3F]);
            valb -= 6;
        }
    }
    if (valb > -6) out.push_back(b64_chars[((val << 8) >> (valb + 8)) & 0x3F]);
    while (out.size() % 4) out.push_back('=');
    return out;
}

std::string Utilities::urlEncode(CURL* curl, const std::string &s) {
    char *enc = curl_easy_escape(curl, s.c_str(), (int)s.length());
    if (!enc) return "";
    std::string out(enc);
    curl_free(enc);
    return out;
}

std::string Utilities::joinArtists(const std::vector<std::string>& artists) {
    std::string result;
    for (size_t i = 0; i < artists.size(); ++i) {
        if (i > 0) result += ", ";
        result += artists[i];
    }
    return result;
}

int Utilities::mapLevelToPopularity(int level) {
    switch (level) {
        case 1: return 10;
        case 2: return 30;
        case 3: return 50;
        case 4: return 70;
        case 5: return 90;
        default: return 50;
    }
}

std::string Utilities::toLower(const std::string& str) {
    std::string res = str;
    std::transform(res.begin(), res.end(), res.begin(), ::tolower);
    return res;
}
