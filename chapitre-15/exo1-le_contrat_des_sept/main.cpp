#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::unordered_map<std::string, std::string> contrat;
    contrat.reserve(static_cast<std::size_t>(n) * 2);

    for (int i = 0; i < n; ++i) {
        std::string format;
        std::string propriete;
        std::string etat;
        std::cin >> format >> propriete >> etat;
        contrat[format + '\x1f' + propriete] = etat;
    }

    int m = 0;
    if (!(std::cin >> m)) {
        return 0;
    }

    int portees = 0;
    int definitives = 0;
    int revisables = 0;
    int muettes = 0;

    std::vector<std::string> a_documenter;
    std::unordered_set<std::string> vus_muets;

    for (int i = 0; i < m; ++i) {
        std::string format;
        std::string propriete;
        std::cin >> format >> propriete;

        std::string verdict;
        auto it = contrat.find(format + '\x1f' + propriete);
        if (it == contrat.end()) {
            verdict = "MUET";
            ++muettes;
            if (vus_muets.insert(format).second) {
                a_documenter.push_back(format);
            }
        } else if (it->second == "LU") {
            verdict = "PORTE";
            ++portees;
        } else if (it->second == "FORMAT_NON") {
            verdict = "PERDU_DEFINITIF";
            ++definitives;
        } else if (it->second == "CHARGEUR_NON") {
            verdict = "PERDU_REVISABLE";
            ++revisables;
        }

        std::cout << format << ' ' << propriete << ' ' << verdict << '\n';
    }

    std::cout << "PORTEES " << portees << '\n';
    std::cout << "DEFINITIVES " << definitives << '\n';
    std::cout << "REVISABLES " << revisables << '\n';
    std::cout << "MUETTES " << muettes << '\n';
    std::cout << "A_DOCUMENTER";
    if (a_documenter.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& fmt : a_documenter) {
            std::cout << ' ' << fmt;
        }
    }
    std::cout << '\n';

    return 0;
}