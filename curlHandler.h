#pragma once
#include <string>
#include <vector>
#include "curl/curl.h"
#include "Utilities.h"

class CurlHandler {
private:
    CURL* curl;
public:
    CurlHandler();
    ~CurlHandler();
    bool isValid() const;
    CURL* get() const;
    std::string performRequest(const std::string& url,
                              const std::vector<std::string>& headers = {},
                              bool is_post = false,
                              const std::string& post_data = "");
};
