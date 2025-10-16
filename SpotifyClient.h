#pragma once
#include <string>
#include <vector>
#include <memory>
#include "CurlHandler.h"
#include "Track.h"
#include "json.hpp"

class SpotifyClient {
private:
    std::string client_id;
    std::string client_secret;
    std::string access_token;
    time_t expires_at;
    std::unique_ptr<CurlHandler> curl_handler;
    bool obtainToken();
public:
    SpotifyClient(const std::string& id, const std::string& secret);
    bool ensureToken();
    std::vector<Track> searchTracks(const std::string &query, int limit = 10);
    std::vector<std::string> getArtistGenres(const std::string& artist_id);
    std::vector<Track> getRecommendations(const Track& seed_track, int level = 3, int limit = 10);
};
