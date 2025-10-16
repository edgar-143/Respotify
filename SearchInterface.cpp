#include "SearchInterface.h"
#include <iostream>

SearchInterface::SearchInterface(const std::string& client_id, const std::string& client_secret) {
    spotify_client = std::make_unique<SpotifyClient>(client_id, client_secret);
}

void SearchInterface::run() {
    std::cout << " == Spotify Music Searcher == 🎵\n";
    std::cout << "Escribe texto para buscar canciones (o 'q' para salir):\n";

    std::string input;
    while (true) {
        std::cout << "\n Buscar> ";
        std::getline(std::cin, input);
        if (!std::cin.good() || input == "q" || input == "Q") break;
        if (input.empty()) continue;

        search_history.push_back(input);
        auto results = spotify_client->searchTracks(input, 7);

        if (results.empty()) {
            std::cout << " No se encontraron resultados.\n";
            continue;
        }

        std::cout << "\n Resultados encontrados:\n";
        for (size_t i = 0; i < results.size(); ++i) {
            results[i].display(i);
        }

        handleRecommendations(results);
    }

    showExitMessage();
}

void SearchInterface::handleRecommendations(const std::vector<Track>& results) {
    std::cout << "\n Elige el índice para recomendaciones (o Enter para nueva búsqueda): ";
    std::string choice;
    std::getline(std::cin, choice);
    if (choice.empty()) return;

    try {
        int index = std::stoi(choice);
        if (index < 0 || index >= (int)results.size()) {
            std::cout << " Índice inválido\n";
            return;
        }

        int level = getRecommendationLevel();
        if (level == -1) return;

        auto recommendations = spotify_client->getRecommendations(results[index], level, 8);
        std::cout << "DEBUG: Cantidad devuelta: " << recommendations.size() << "\n";

        displayRecommendations(recommendations, level);

    } catch (const std::exception& e) {
        std::cout << "Entrada inválida\n";
    }
}

int SearchInterface::getRecommendationLevel() {
    std::cout << " Nivel de recomendación (1-5):\n";
    std::cout << "1 - Muy poco conocido\n";
    std::cout << "2 - Poco conocido\n";
    std::cout << "3 - Moderado\n";
    std::cout << "4 - Conocido\n";
    std::cout << "5 - Muy conocido\n";
    std::cout << "Elige (1-5) o Enter para cancelar: ";

    std::string level_str;
    std::getline(std::cin, level_str);
    if (level_str.empty()) return -1;

    try {
        int level = std::stoi(level_str);
        return std::max(1, std::min(5, level));
    } catch (...) {
        return 3;
    }
}

void SearchInterface::displayRecommendations(const std::vector<Track>& recommendations, int level) {
    std::cout << "\n === Recomendaciones (Nivel " << level << ") ===\n";
    if (recommendations.empty()) {
        std::cout << " No se encontraron recomendaciones.\n";
        return;
    }

    for (const auto& track : recommendations) {
        std::cout << " ";
        track.display();
    }
}

void SearchInterface::showExitMessage() {
    std::cout << "\n Resumen de búsquedas:\n";
    if (search_history.empty()) {
        std::cout << "No se realizaron búsquedas.\n";
    } else {
        for (const auto& search : search_history) {
            std::cout << "• " << search << "\n";
        }
    }
    std::cout << "\n ¡Hasta pronto!\n";
}
