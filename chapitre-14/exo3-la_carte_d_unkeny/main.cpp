#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, int> dossiers;
    int racine = 0;
    int fichiers = 0;

    std::string chemin;
    while (std::cin >> chemin) {
        ++fichiers;
        size_t pos = chemin.find('/');
        if (pos == std::string::npos) {
            ++racine;
        } else {
            std::string dossier = chemin.substr(0, pos);
            ++dossiers[dossier];
        }
    }

    for (const auto& paire : dossiers) {
        std::cout << paire.first << " " << paire.second << "\n";
    }

    std::string deborde = "AUCUN";
    if (dossiers.size() >= 2) {
        std::string max_dossier;
        int max_val = 0;
        int second_max_val = 0;

        for (const auto& paire : dossiers) {
            if (paire.second > max_val) {
                second_max_val = max_val;
                max_val = paire.second;
                max_dossier = paire.first;
            } else if (paire.second > second_max_val) {
                second_max_val = paire.second;
            }
        }

        if (max_val >= 6 && max_val >= 3 * second_max_val) {
            deborde = max_dossier;
        }
    }

    std::cout << "RACINE " << racine << "\n";
    std::cout << "DOSSIERS " << dossiers.size() << "\n";
    std::cout << "FICHIERS " << fichiers << "\n";
    std::cout << "DEBORDE " << deborde << "\n";

    return 0;
}