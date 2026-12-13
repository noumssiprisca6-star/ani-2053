#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Evenement {
    long long minute;
    std::string action;
};

int main() {
    std::vector<Evenement> evenements;
    long long minute;
    std::string action;

    while (std::cin >> minute >> action) {
        evenements.push_back({minute, action});
        if (action == "FIN") {
            break;
        }
    }

    if (evenements.empty()) {
        return 0;
    }

    std::map<std::string, long long> durees = {
        {"MESURE", 0},
        {"CARTE", 0},
        {"LISTE", 0},
        {"PROPOSITION", 0},
        {"SOURCE", 0}
    };

    std::map<std::string, int> premiere_apparition;

    for (size_t i = 0; i + 1 < evenements.size(); ++i) {
        long long duree = evenements[i + 1].minute - evenements[i].minute;
        const std::string& act = evenements[i].action;
        if (durees.find(act) != durees.end()) {
            durees[act] += duree;
        }
        if (premiere_apparition.find(act) == premiere_apparition.end()) {
            premiere_apparition[act] = static_cast<int>(i);
        }
    }

    int index_premiere_carte = static_cast<int>(evenements.size());
    if (premiere_apparition.find("CARTE") != premiere_apparition.end()) {
        index_premiere_carte = premiere_apparition["CARTE"];
    }

    long long source_avant_carte = 0;
    for (size_t i = 0; i + 1 < evenements.size(); ++i) {
        if (static_cast<int>(i) < index_premiere_carte && evenements[i].action == "SOURCE") {
            source_avant_carte += evenements[i + 1].minute - evenements[i].minute;
        }
    }

    std::vector<std::string> quatre_pas = {"MESURE", "CARTE", "LISTE", "PROPOSITION"};
    int livrables = 0;
    for (const std::string& pas : quatre_pas) {
        if (premiere_apparition.find(pas) != premiere_apparition.end()) {
            ++livrables;
        }
    }

    long long temps = evenements.back().minute - evenements.front().minute;

    std::string verdict;
    if (livrables < 4) {
        verdict = "INCOMPLET";
    } else if (!(premiere_apparition["MESURE"] < premiere_apparition["CARTE"] &&
                 premiere_apparition["CARTE"] < premiere_apparition["LISTE"] &&
                 premiere_apparition["LISTE"] < premiere_apparition["PROPOSITION"])) {
        verdict = "DESORDRE";
    } else if (source_avant_carte > 0) {
        verdict = "SOURCE_TROP_TOT";
    } else if (temps > 120) {
        verdict = "HORS_TEMPS";
    } else {
        verdict = "METHODE_TENUE";
    }

    std::cout << "MESURE " << durees["MESURE"] << "\n";
    std::cout << "CARTE " << durees["CARTE"] << "\n";
    std::cout << "LISTE " << durees["LISTE"] << "\n";
    std::cout << "PROPOSITION " << durees["PROPOSITION"] << "\n";
    std::cout << "SOURCE " << durees["SOURCE"] << "\n";
    std::cout << "SOURCE_AVANT_CARTE " << source_avant_carte << "\n";
    std::cout << "LIVRABLES " << livrables << "\n";
    std::cout << "TEMPS " << temps << "\n";
    std::cout << "VERDICT " << verdict << "\n";

    return 0;
}