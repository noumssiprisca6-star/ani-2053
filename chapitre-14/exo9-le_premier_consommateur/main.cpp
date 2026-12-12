#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

int main() {
    std::set<std::string> offres;
    std::vector<std::string> ordre_calculs;
    std::map<std::string, int> compte_calculs;
    int appels = 0;

    std::string mot1, mot2, mot3;
    while (std::cin >> mot1) {
        if (mot1 == "OFFRE") {
            std::cin >> mot2;
            offres.insert(mot2);
        } else {
            std::cin >> mot2 >> mot3;
            if (mot2 == "CALCULE") {
                if (compte_calculs.find(mot3) == compte_calculs.end()) {
                    ordre_calculs.push_back(mot3);
                }
                ++compte_calculs[mot3];
            } else if (mot2 == "APPELLE") {
                ++appels;
            }
        }
    }

    int manques = 0;
    int doublons = 0;
    std::string premier_manque = "AUCUN";
    int max_manque = 0;

    for (const std::string& nom : ordre_calculs) {
        int k = compte_calculs[nom];
        if (offres.find(nom) != offres.end()) {
            std::cout << nom << " DOUBLON " << k << "\n";
            ++doublons;
        } else {
            std::cout << nom << " MANQUE " << k << "\n";
            ++manques;
            if (k > max_manque) {
                max_manque = k;
                premier_manque = nom;
            }
        }
    }

    std::cout << "APPELS " << appels << "\n";
    std::cout << "MANQUES " << manques << "\n";
    std::cout << "DOUBLONS " << doublons << "\n";
    std::cout << "PREMIER_MANQUE " << premier_manque << "\n";

    return 0;
}