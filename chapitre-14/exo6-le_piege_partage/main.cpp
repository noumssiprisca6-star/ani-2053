#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Correction {
    std::string endroit;
    long long appelants;
};

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<std::string> ordre_etiquettes;
    std::map<std::string, std::set<std::string>> apps_par_etiquette;
    std::map<std::string, int> commentaires_par_etiquette;

    for (int i = 0; i < n; ++i) {
        std::string application, lieu, etiquette;
        std::cin >> application >> lieu >> etiquette;

        if (apps_par_etiquette.find(etiquette) == apps_par_etiquette.end()) {
            ordre_etiquettes.push_back(etiquette);
        }
        apps_par_etiquette[etiquette].insert(application);
        ++commentaires_par_etiquette[etiquette];
    }

    int m = 0;
    if (std::cin >> m) {
        std::map<std::string, Correction> meilleure_correction;

        for (int i = 0; i < m; ++i) {
            std::string etiquette, endroit;
            long long appelants;
            std::cin >> etiquette >> endroit >> appelants;

            auto it = meilleure_correction.find(etiquette);
            if (it == meilleure_correction.end() || appelants < it->second.appelants) {
                meilleure_correction[etiquette] = {endroit, appelants};
            }
        }

        int total_bibliotheque = 0;
        int total_locaux = 0;
        int commentaires_evites = 0;
        long long casse_total = 0;

        for (const std::string& etiquette : ordre_etiquettes) {
            int k = static_cast<int>(apps_par_etiquette[etiquette].size());
            if (k >= 2) {
                ++total_bibliotheque;
                commentaires_evites += commentaires_par_etiquette[etiquette];

                auto it = meilleure_correction.find(etiquette);
                if (it != meilleure_correction.end()) {
                    std::cout << etiquette << " BIBLIOTHEQUE " << k
                              << " CORRIGER " << it->second.endroit
                              << " CASSE " << it->second.appelants << "\n";
                    casse_total += it->second.appelants;
                } else {
                    std::cout << etiquette << " BIBLIOTHEQUE " << k
                              << " CORRIGER AUCUN\n";
                }
            } else {
                ++total_locaux;
                std::cout << etiquette << " LOCAL " << k << "\n";
            }
        }

        std::cout << "BIBLIOTHEQUE " << total_bibliotheque << "\n";
        std::cout << "LOCAUX " << total_locaux << "\n";
        std::cout << "COMMENTAIRES_EVITES " << commentaires_evites << "\n";
        std::cout << "CASSE_TOTAL " << casse_total << "\n";
    }

    return 0;
}