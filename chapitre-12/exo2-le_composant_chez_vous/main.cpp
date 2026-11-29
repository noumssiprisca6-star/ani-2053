#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string kw_intervalle;
    long long intervalle = 0;
    std::string kw_document;
    std::string chemin;

    if (!(std::cin >> kw_intervalle >> intervalle >> kw_document >> chemin)) {
        return 0;
    }

    std::string nom_secours = (chemin == "-")
        ? "planche-sans-nom.nkref.auto"
        : (chemin + ".auto");

    long long t = 0;
    long long e = 0;
    bool change = false;
    bool disque_ok = true;
    long long sauvegardes = 0;
    long long echecs = 0;

    auto saved = [&]() {
        change = false;
        e = 0;
    };

    std::string cmd;
    while (std::cin >> cmd) {
        if (cmd == "TOUCH") {
            change = true;
        } else if (cmd == "TICK") {
            long long d = 0;
            std::cin >> d;
            if (d > 0) {
                e += d;
                t += d;
            }
            if (change && e >= intervalle) {
                if (disque_ok) {
                    std::cout << t << " SECOURS\n";
                    ++sauvegardes;
                    saved();
                } else {
                    std::cout << t << " ECHEC\n";
                    ++echecs;
                }
            }
        } else if (cmd == "CTRL_S") {
            if (disque_ok) {
                std::cout << t << " MANUELLE\n";
                saved();
            } else {
                std::cout << t << " MANUELLE_ECHEC\n";
                ++echecs;
            }
        } else if (cmd == "DISQUE") {
            std::string etat;
            std::cin >> etat;
            disque_ok = (etat == "OK");
        }
    }

    std::cout << "SAUVEGARDES " << sauvegardes << '\n';
    std::cout << "ECHECS " << echecs << '\n';
    std::cout << "EN_ATTENTE " << (change ? "OUI" : "NON") << '\n';
    std::cout << "SECOURS_NOM " << nom_secours << '\n';

    return 0;
}