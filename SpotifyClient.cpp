#include "SpotifyClient.h"
#include <iostream>
using json = nlohmann::json;

SpotifyClient::SpotifyClient(const std::string& id, const std::string& secret)
    : client_id(id), client_secret(secret), expires_at(0) {
    curl_handler = std::make_unique<CurlHandler>();
}

bool SpotifyClient::ensureToken() {
    time_t now = time(nullptr);
    if (access_token.empty() || now >= expires_at - 30) {
        return obtainToken();
    }
    return true;
}

std::vector<Track> SpotifyClient::searchTracks(const std::string &query, int limit) {
    std::vector<Track> results;
    if (!ensureToken()) {
        std::cerr << "No se pudo obtener token\n";
        return results;
    }
    if (!curl_handler->isValid()) return results;

    std::string encoded_query = Utilities::urlEncode(curl_handler->get(), query);
    std::string url = "https://api.spotify.com/v1/search?q=" + encoded_query +
                         "&type=track&limit=" + std::to_string(limit);

    std::cout << "[DEBUG] URL: " << url << "\n";

    std::vector<std::string> headers = {
        "Authorization: Bearer " + access_token,
        "Accept: application/json"
    };

    std::string response = curl_handler->performRequest(url, headers, false, "");

    if (response.empty()) {
        std::cerr << "No se recibió respuesta de Spotify.\n";
        return results;
    }

    try {
        auto json_data = json::parse(response);

        if (json_data.contains("error")) {
            std::cerr << "Spotify error: " << json_data["error"]["message"] << "\n";
            return results;
        }

        if (!json_data.contains("tracks") || !json_data["tracks"].contains("items")) {
            std::cerr << "Estructura JSON inesperada\n";
            return results;
        }

        auto items = json_data["tracks"]["items"];
        for (auto &item : items) {
            try {
                if (!item.is_null()) {
                    Track track(item);
                    if (!track.getId().empty() && !track.getName().empty()) {
                        results.push_back(track);
                    }
                }
            } catch (const std::exception &e) {
                std::cerr << "Error creando Track (se omite): " << e.what() << "\n";
                continue;
            }
        }

    } catch (const std::exception &e) {
        std::cerr << "JSON parse error: " << e.what() << "\n";
        std::cerr << "Respuesta cruda: " << response.substr(0, 500) << "...\n";
    }

    return results;
}

std::vector<std::string> SpotifyClient::getArtistGenres(const std::string& artist_id) {
    std::vector<std::string> genres;
    if (!ensureToken() || !curl_handler->isValid()) return genres;

    std::string url = "https://api.spotify.com/v1/artists/" + artist_id;
    std::vector<std::string> headers = {
        "Authorization: Bearer " + access_token,
        "Accept: application/json"
    };

    std::string response = curl_handler->performRequest(url, headers, false, "");
    if (response.empty()) return genres;

    try {
        auto json_data = json::parse(response);
        if (json_data.contains("genres") && json_data["genres"].is_array()) {
            for (const auto& g : json_data["genres"]) {
                if (g.is_string()) genres.push_back(g);
            }
        }
    } catch (...) {}
    return genres;
}

std::vector<Track> SpotifyClient::getRecommendations(const Track& seed_track, int level, int limit) {
    std::vector<Track> recommendations;
    if (!ensureToken() || !curl_handler->isValid()) return recommendations;

    std::string track_id = seed_track.getId();
    std::string artist_id = seed_track.getArtistId();
    std::vector<std::string> genres = getArtistGenres(artist_id);

    int target_popularity = Utilities::mapLevelToPopularity(level);
    int min_pop = std::max(0, target_popularity - 20);
    int max_pop = std::min(100, target_popularity + 20);

    std::string url = "https://api.spotify.com/v1/recommendations?";
    url += "seed_tracks=" + Utilities::urlEncode(curl_handler->get(), track_id);
    if (!artist_id.empty()) url += "&seed_artists=" + artist_id;
    if (!genres.empty()) url += "&seed_genres=" + Utilities::urlEncode(curl_handler->get(), genres[0]);
    url += "&min_popularity=" + std::to_string(min_pop);
    url += "&max_popularity=" + std::to_string(max_pop);
    url += "&limit=" + std::to_string(limit);

    std::vector<std::string> headers = {
        "Authorization: Bearer " + access_token,
        "Accept: application/json"
    };

    std::string response = curl_handler->performRequest(url, headers, false, "");
    if (response.empty()) return recommendations;

    try {
        auto json_data = json::parse(response);
        for (const auto& item : json_data["tracks"]) {
            recommendations.emplace_back(item);
        }
    } catch (...) {}
    return recommendations;
}

bool SpotifyClient::obtainToken() {
    if (!curl_handler->isValid()) return false;

    std::string auth = client_id + ":" + client_secret;
    std::string auth_b64 = Utilities::base64Encode(auth);

    std::vector<std::string> headers = {
        "Authorization: Basic " + auth_b64,
        "Content-Type: application/x-www-form-urlencoded"
    };

    std::string response = curl_handler->performRequest(
        "https://accounts.spotify.com/api/token",
        headers,
        true,
        "grant_type=client_credentials"
    );

    if (response.empty()) return false;

    try {
        auto json_data = json::parse(response);
        access_token = json_data.value("access_token", "");
        if (access_token.empty()) {
            std::cerr << "Error: Token vacío recibido\n";
            return false;
        }
        int expires_in = json_data.value("expires_in", 3600);
        expires_at = time(nullptr) + expires_in;
        std::cout << "[DEBUG] Access Token obtenido correctamente\n";
        return true;
    } catch (const std::exception &e) {
        std::cerr << "JSON parse error (token): " << e.what() << "\n";
        std::cerr << "Respuesta: " << response << "\n";
        return false;
    }
}
