#include <iostream>
#include <set>
#include <string>

long long arrondir_moitie_haut(long long numerateur, long long denominateur) {
    return (2 * numerateur + denominateur) / (2 * denominateur);
}

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    int fichiers = 0;
    long long regles = 0;
    long long glue = 0;
    std::set<std::string> dossiers;

    for (int i = 0; i < n; ++i) {
        std::string chemin, genre;
        long long lignes;
        std::cin >> chemin >> lignes >> genre;

        if (genre == "PROJET") {
            continue;
        }

        ++fichiers;
        if (genre == "REGLES") {
            regles += lignes;
        } else if (genre == "GLUE") {
            glue += lignes;
        }

        size_t pos = chemin.rfind('/');
        if (pos == std::string::npos) {
            dossiers.insert(".");
        } else {
            dossiers.insert(chemin.substr(0, pos));
        }
    }

    long long total_lignes = regles + glue;

    std::string rapport;
    if (regles == 0 && glue == 0) {
        rapport = "AUCUN";
    } else if (regles == 0) {
        rapport = "SANS_REGLES";
    } else if (glue == 0) {
        rapport = "SANS_GLUE";
    } else if (glue >= regles) {
        long long k = arrondir_moitie_haut(glue, regles);
        rapport = "1:" + std::to_string(k);
    } else {
        long long k = arrondir_moitie_haut(regles, glue);
        rapport = std::to_string(k) + ":1";
    }

    std::string lecture;
    if (fichiers == 0) {
        lecture = "AUCUNE";
    } else if (dossiers.size() >= 2) {
        lecture = "PAR_DOSSIERS";
    } else {
        lecture = "BOUT_EN_BOUT";
    }

    std::cout << "FICHIERS " << fichiers << "\n";
    std::cout << "LIGNES " << total_lignes << "\n";
    std::cout << "REGLES " << regles << "\n";
    std::cout << "GLUE " << glue << "\n";
    std::cout << "RAPPORT " << rapport << "\n";
    std::cout << "DOSSIERS " << dossiers.size() << "\n";
    std::cout << "LECTURE " << lecture << "\n";

    return 0;
}