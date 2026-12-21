#include <cstddef>
#include <deque>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t profondeur = 0;
    long long valeur = 0;
    if (!(std::cin >> profondeur >> valeur)) {
        return 0;
    }

    std::deque<long long> passe;
    std::vector<long long> futur;
    long long dernier_geste = 0;

    std::size_t empiles = 0;
    std::size_t fusionnes = 0;
    std::size_t oublies = 0;

    std::string line;
    std::getline(std::cin, line);
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        std::istringstream iss(line);
        std::string ordre;
        if (!(iss >> ordre)) {
            continue;
        }

        if (ordre == "AVANT") {
            long long g = 0;
            iss >> g;
            if (g != 0 && g == dernier_geste && !passe.empty()) {
                ++fusionnes;
            } else {
                dernier_geste = g;
                passe.push_back(valeur);
                ++empiles;
                futur.clear();
                while (passe.size() > profondeur) {
                    passe.pop_front();
                    ++oublies;
                }
            }
        } else if (ordre == "POSER") {
            long long v = 0;
            iss >> v;
            valeur = v;
        } else if (ordre == "FIN") {
            dernier_geste = 0;
        } else if (ordre == "ANNULER") {
            if (passe.empty()) {
                std::cout << "ANNULER RIEN\n";
            } else {
                futur.push_back(valeur);
                valeur = passe.back();
                passe.pop_back();
                dernier_geste = 0;
                std::cout << "ANNULER " << valeur << '\n';
            }
        } else if (ordre == "REFAIRE") {
            if (futur.empty()) {
                std::cout << "REFAIRE RIEN\n";
            } else {
                passe.push_back(valeur);
                valeur = futur.back();
                futur.pop_back();
                dernier_geste = 0;
                std::cout << "REFAIRE " << valeur << '\n';
            }
        } else if (ordre == "VIDER") {
            passe.clear();
            futur.clear();
            dernier_geste = 0;
        }
    }

    std::cout << "VALEUR " << valeur << '\n';
    std::cout << "PASSES " << passe.size() << '\n';
    std::cout << "FUTURS " << futur.size() << '\n';
    std::cout << "EMPILES " << empiles << '\n';
    std::cout << "FUSIONNES " << fusionnes << '\n';
    std::cout << "OUBLIES " << oublies << '\n';

    return 0;
}