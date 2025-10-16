#include "CurlHandler.h"
#include <iostream>

CurlHandler::CurlHandler() : curl(curl_easy_init()) {
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
        curl_easy_setopt(curl, CURLOPT_SSLVERSION, CURL_SSLVERSION_TLSv1_2);
    }
}

CurlHandler::~CurlHandler() {
    if (curl) {
        curl_easy_cleanup(curl);
    }
}

bool CurlHandler::isValid() const { return curl != nullptr; }
CURL* CurlHandler::get() const { return curl; }

std::string CurlHandler::performRequest(const std::string& url,
                              const std::vector<std::string>& headers,
                              bool is_post,
                              const std::string& post_data) {
    std::cout << url << std::endl;
    if (!curl) return "";

    std::string response;
    struct curl_slist* header_list = nullptr;

    for (const auto& header : headers) {
        header_list = curl_slist_append(header_list, header.c_str());
    }

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, header_list);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, Utilities::writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

    if (is_post) {
        curl_easy_setopt(curl, CURLOPT_POST, 1L);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, post_data.c_str());
    } else {
        curl_easy_setopt(curl, CURLOPT_HTTPGET, 1L);
    }

    CURLcode res = curl_easy_perform(curl);
    long http_code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
    curl_slist_free_all(header_list);

    if (res != CURLE_OK) {
        std::cerr << "CURL error: " << curl_easy_strerror(res) << "\n";
        return "";
    }

    if (http_code == 401) {
        std::cerr << "Error: Token inválido o expirado\n";
    }

    return response;
}
