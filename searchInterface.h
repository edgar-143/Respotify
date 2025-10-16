#pragma once
#include <memory>
#include <vector>
#include <string>
#include "SpotifyClient.h"
#include "Track.h"

class SearchInterface {
private:
    std::unique_ptr<SpotifyClient> spotify_client;
    std::vector<std::string> search_history;
    void handleRecommendations(const std::vector<Track>& results);
    int getRecommendationLevel();
    void displayRecommendations(const std::vector<Track>& recommendations, int level);
    void showExitMessage();
public:
    SearchInterface(const std::string& client_id, const std::string& client_secret);
    void run();
};
