#include <iostream>
#include <filesystem>
#include <cstdlib>
#include <fstream>
#include <string>

namespace fs = std::filesystem;

// Simple function to read two lines from config.json
bool readConfig(const std::string& path, std::string& repoPath, std::string& commitMessage) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return false;
    }

    std::getline(file, repoPath);       // First line = repo path
    std::getline(file, commitMessage);  // Second line = commit message
    return true;
}

int main() {
    std::string repoPath;
    std::string commitMessage;

    // Read config from config.txt (2 lines)
    if (!readConfig("../config.txt", repoPath, commitMessage)) {
        std::cerr << "Impossible de lire config.txt\n";
        return 1;
    }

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
};
