#include "Track.h"
#include <iostream>

using json = nlohmann::json;

Track::Track(const json& data) {
    id = data.contains("id") && !data["id"].is_null() ? data["id"].get<std::string>() : "";
    name = data.contains("name") && !data["name"].is_null() ? data["name"].get<std::string>() : "";
    album = (data.contains("album") && data["album"].contains("name") && !data["album"]["name"].is_null())
        ? data["album"]["name"].get<std::string>() : "";
    popularity = data.value("popularity", -1);
    duration_ms = data.value("duration_ms", 0);
    preview_url = data.contains("preview_url") && !data["preview_url"].is_null() ? data["preview_url"].get<std::string>() : "";
    artist_id = (data.contains("artists") && data["artists"].is_array() && !data["artists"].empty() &&
                 data["artists"][0].contains("id") && !data["artists"][0]["id"].is_null())
        ? data["artists"][0]["id"].get<std::string>() : "";

    // Extraer artistas
    artists.clear();
    if (data.contains("artists") && data["artists"].is_array()) {
        for (const auto& art : data["artists"]) {
            if (art.contains("name") && !art["name"].is_null())
                artists.push_back(art["name"].get<std::string>());
        }
    }
    genre = data.contains("genre") && !data["genre"].is_null() ? data["genre"].get<std::string>() : "";
}

Track::Track() : popularity(-1), duration_ms(0) {}

std::string Track::getId() const { return id; }
std::string Track::getName() const { return name; }
std::vector<std::string> Track::getArtists() const { return artists; }
std::string Track::getAlbum() const { return album; }
int Track::getPopularity() const { return popularity; }
int Track::getDurationMs() const { return duration_ms; }
std::string Track::getPreviewUrl() const { return preview_url; }
std::string Track::getGenre() const { return genre; }
std::string Track::getArtistsString() const {
    std::string result;
    for (size_t i = 0; i < artists.size(); ++i) {
        if (i > 0) result += ", ";
        result += artists[i];
    }
    return result;
}
std::string Track::getArtistId() const { return artist_id; }

void Track::display(int index) const {
    if (index >= 0) {
        std::cout << "[" << index << "] ";
    }
    std::cout << name << " - " << getArtistsString();
    std::cout << " (album: " << album << ", pop: " << popularity << ")\n";
}
