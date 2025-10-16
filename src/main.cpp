#include <iostream>
#include <filesystem>
#include <cstdlib>
#include <fstream>
#include <string>
#include "json.hpp" // json.hpp must be in src/

namespace fs = std::filesystem;
using json = nlohmann::json;

// Read JSON config
bool readConfig(const fs::path& path, std::string& commitMessage) {
    std::ifstream file(path);
    if (!file.is_open()) return false;

    try {
        json j;
        file >> j;
        commitMessage = j.at("commit_message").get<std::string>();
    } catch (const std::exception& e) {
        std::cerr << "Erreur JSON : " << e.what() << std::endl;
        return false;
    }

    return true;
}

int main() {
    // Determine project root = folder containing config.json
    fs::path exePath = fs::current_path(); // current build folder
    fs::path configPath = exePath.parent_path() / "config.json";

    if (!fs::exists(configPath)) {
        std::cerr << "Impossible de trouver config.json dans " << configPath << std::endl;
        return 1;
    }

    std::string commitMessage;
    if (!readConfig(configPath, commitMessage)) {
        std::cerr << "Impossible de lire config.json dans " << configPath << std::endl;
        return 1;
    }

    fs::path repoPath = configPath.parent_path(); // repo is the folder containing config.json
    std::cout << "Parcours du dossier : " << repoPath << std::endl;

    // Add all files
    for (const auto& entry : fs::recursive_directory_iterator(repoPath)) {
        if (fs::is_regular_file(entry)) {
            std::string command = "git add \"" + entry.path().string() + "\"";
            std::system(command.c_str());
        }
    }

    // Commit and push
    std::string commitCmd = "git commit -m \"" + commitMessage + "\"";
    std::system(commitCmd.c_str());
    std::system("git push");

    std::cout << "Toutes les sources et documents ont été poussés sur GitHub !" << std::endl;
    return 0;
}
