#include <iostream>
#include <set>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> membres_ordre;
    std::set<std::string> membres_vus;

    std::vector<std::string> methodes_publiques_ordre;
    std::set<std::string> methodes_publiques_vues;

    std::set<std::string> appelants_fichiers;
    std::set<std::string> applications_vues;
    bool appele_par_moteur = false;

    long long corps_evites = 0;

    std::string genre;
    while (std::cin >> genre) {
        if (genre == "MEMBRE") {
            std::string nom;
            std::cin >> nom;
            if (membres_vus.insert(nom).second) {
                membres_ordre.push_back(nom);
            }
        } else if (genre == "METHODE") {
            std::string nom, acces;
            std::cin >> nom >> acces;
            if (acces == "PUBLIQUE") {
                if (methodes_publiques_vues.insert(nom).second) {
                    methodes_publiques_ordre.push_back(nom);
                }
            }
        } else if (genre == "CORPS") {
            std::string nom;
            long long lignes;
            std::cin >> nom >> lignes;
            corps_evites += lignes;
        } else if (genre == "APPEL") {
            std::string chemin;
            std::cin >> chemin;
            appelants_fichiers.insert(chemin);

            if (chemin.rfind("Engine/", 0) == 0 || chemin.rfind("Kernel/", 0) == 0) {
                appele_par_moteur = true;
            } else if (chemin.rfind("Applications/", 0) == 0) {
                size_t debut_app = std::string("Applications/").size();
                size_t slash_pos = chemin.find('/', debut_app);
                if (slash_pos != std::string::npos) {
                    std::string app_nom = chemin.substr(debut_app, slash_pos - debut_app);
                    applications_vues.insert(app_nom);
                }
            }
        }
    }

    std::cout << "POSSEDE " << membres_ordre.size();
    for (const std::string& m : membres_ordre) {
        std::cout << " " << m;
    }
    std::cout << "\n";

    std::cout << "APPELE_PAR ";
    if (appelants_fichiers.empty()) {
        std::cout << "PERSONNE\n";
    } else if (appele_par_moteur) {
        std::cout << "MOTEUR\n";
    } else if (applications_vues.size() == 1 && !appele_par_moteur) {
        std::cout << "UNE_APPLICATION " << *applications_vues.begin() << "\n";
    } else {
        std::cout << "APPLICATIONS " << applications_vues.size() << "\n";
    }

    std::cout << "APPELANTS " << appelants_fichiers.size() << "\n";

    std::cout << "PROMET " << methodes_publiques_ordre.size();
    for (const std::string& p : methodes_publiques_ordre) {
        std::cout << " " << p;
    }
    std::cout << "\n";

    std::cout << "CORPS_EVITES " << corps_evites << "\n";

    if (membres_ordre.size() <= 3) {
        std::cout << "VERDICT SIMPLE\n";
    } else {
        std::cout << "VERDICT RICHE\n";
    }

    return 0;
}