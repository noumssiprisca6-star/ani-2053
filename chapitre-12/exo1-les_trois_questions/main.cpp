#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

namespace {

bool est_glue(const std::string& besoin) {
    return besoin == "FENETRE" || besoin == "SOURIS" ||
           besoin == "CLAVIER" || besoin == "GPU";
}

bool est_decouper(const std::string& besoin) {
    return besoin == "DISQUE" || besoin == "HORLOGE" || besoin == "RESEAU";
}

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string mot_cle;
    if (!(std::cin >> mot_cle)) {
        return 0;
    }

    int k = 0;
    std::cin >> k;
    std::unordered_set<std::string> intouchables;
    intouchables.reserve(static_cast<std::size_t>(k));
    for (int i = 0; i < k; ++i) {
        std::string x;
        std::cin >> x;
        intouchables.insert(x);
    }

    int n = 0;
    std::cin >> n;

    int purs = 0;
    int a_revoir = 0;
    int filets_a_poser = 0;
    std::vector<std::string> prets;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        int b = 0;
        std::cin >> nom >> b;

        bool a_glue = false;
        bool a_decouper = false;
        for (int j = 0; j < b; ++j) {
            std::string besoin;
            std::cin >> besoin;
            if (est_glue(besoin)) {
                a_glue = true;
            } else if (est_decouper(besoin)) {
                a_decouper = true;
            }
        }

        std::string lieu = "FICHIER_PUR";
        if (a_glue) {
            lieu = "GLUE";
        } else if (a_decouper) {
            lieu = "DECOUPER";
        }

        int t = 0;
        std::cin >> t;
        std::string premiere_intouchable;
        bool touche_intouchable = false;
        for (int j = 0; j < t; ++j) {
            std::string partie;
            std::cin >> partie;
            if (!touche_intouchable && intouchables.count(partie) > 0) {
                touche_intouchable = true;
                premiere_intouchable = partie;
            }
        }

        int e = 0;
        std::cin >> e;
        std::string filet = (e == 0) ? "FILET_D_ABORD" : "FILET_EXISTANT";

        std::string touche_texte = touche_intouchable
            ? ("REVOIR " + premiere_intouchable)
            : "INTACT";

        std::cout << nom << ' ' << lieu << ' ' << touche_texte << ' ' << filet << '\n';

        if (lieu == "FICHIER_PUR") {
            ++purs;
        }
        if (touche_intouchable) {
            ++a_revoir;
        }
        if (filet == "FILET_D_ABORD") {
            ++filets_a_poser;
        }
        if (!touche_intouchable && filet == "FILET_EXISTANT") {
            prets.push_back(nom);
        }
    }

    std::cout << "PURS " << purs << '\n';
    std::cout << "A_REVOIR " << a_revoir << '\n';
    std::cout << "FILETS_A_POSER " << filets_a_poser << '\n';
    std::cout << "PRETS";
    if (prets.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& p : prets) {
            std::cout << ' ' << p;
        }
    }
    std::cout << '\n';

    return 0;
}