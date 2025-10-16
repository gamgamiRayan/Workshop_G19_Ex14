#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include "json.hpp"  // nlohmann JSON library

namespace fs = std::filesystem;
using json = nlohmann::json;

// Read config.json (repo_path and commit_message)
bool readConfig(const std::string& path, std::string& repoPath, std::string& commitMessage) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return false;
    }
    json j;
    file >> j;
    if (!j.contains("repo_path") || !j.contains("commit_message")) return false;
    repoPath = j["repo_path"];
    commitMessage = j["commit_message"];
    return true;
}

// Check if path contains "build" (ignore build folder)
bool shouldIgnore(const fs::path& path) {
    std::string str = path.string();
    return str.find("build") != std::string::npos;
}

int main() {
    std::string repoPath;
    std::string commitMessage;

    // Read config from root config.json
    if (!readConfig("../config.json", repoPath, commitMessage)) {
        std::cerr << "Impossible de lire config.json\n";
        return 1;
    }

    std::cout << "Parcours du dossier : " << repoPath << std::endl;

    // Add all files except build/
    for (const auto& entry : fs::recursive_directory_iterator(repoPath)) {
        if (fs::is_regular_file(entry) && !shouldIgnore(entry.path())) {
            std::string command = "git add \"" + entry.path().string() + "\"";
            std::system(command.c_str());
        }
    }

    // Commit changes
    std::string commitCmd = "git commit -m \"" + commitMessage + "\"";
    int commitResult = std::system(commitCmd.c_str());
    if (commitResult != 0) {
        std::cout << "Rien à committer.\n";
    }

    // Push changes
    int pushResult = std::system("git push");
    if (pushResult != 0) {
        std::cerr << "Erreur lors du push. Vérifiez l'URL du dépôt et vos identifiants.\n";
        return 1;
    }

    std::cout << "Toutes les sources et documents ont été poussés sur GitHub !\n";
    return 0;
}
