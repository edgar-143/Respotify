
#pragma once
#include <string>
#include <vector>
#include "json.hpp"

class Track {
private:
    std::string id;
    std::string name;
    std::vector<std::string> artists;
    std::string album;
    int popularity;
    int duration_ms;
    std::string preview_url;
    std::string genre;
    std::string artist_id;
public:
    Track();
    Track(const nlohmann::json& data);
    // Constructor desde JSON si usas nlohmann::json
    // Track(const nlohmann::json& data);

    std::string getId() const;
    std::string getName() const;
    std::vector<std::string> getArtists() const;
    std::string getAlbum() const;
    int getPopularity() const;
    int getDurationMs() const;
    std::string getPreviewUrl() const;
    std::string getGenre() const;
    std::string getArtistsString() const;
    std::string getArtistId() const;
    void display(int index = -1) const;
};
