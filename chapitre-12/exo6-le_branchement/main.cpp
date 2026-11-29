#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

struct Event {
    long long time;
    std::string type;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string kw_mode, mode;
    std::string kw_intervalle;
    long long intervalle = 0;
    std::string kw_doc, document_depart;

    if (!(std::cin >> kw_mode >> mode >> kw_intervalle >> intervalle >> kw_doc >> document_depart)) {
        return 0;
    }

    std::vector<Event> events;
    long long t = 0;
    std::string quoi;
    while (std::cin >> t >> quoi) {
        events.push_back({t, quoi});
    }

    bool naif = (mode == "NAIF");
    std::string chemin_courant = document_depart;
    std::unordered_map<std::string, long long> fichiers;
    fichiers[document_depart] = 0;

    bool etoile = false;
    bool change = false;
    long long e = 0;
    long long v = 0;

    std::size_t idx = 0;
    long long s = 0;
    bool fini = false;

    while (!fini) {
        while (idx < events.size() && events[idx].time == s) {
            const std::string& action = events[idx].type;
            ++idx;

            if (action == "FIN") {
                fini = true;
                break;
            } else if (action == "CHANGE") {
                ++v;
                change = true;
                etoile = true;
            } else if (action == "CTRL_S") {
                fichiers[chemin_courant] = v;
                std::cout << s << " MANUEL " << chemin_courant << ' ' << v << '\n';
                etoile = false;
                change = false;
                e = 0;
            }
        }

        if (fini) {
            break;
        }

        if (s >= 1) {
            ++e;
            if (change && e >= intervalle) {
                std::string chemin_secours = chemin_courant + ".auto";
                fichiers[chemin_secours] = v;
                std::cout << s << " AUTO " << chemin_secours << ' ' << v << '\n';
                change = false;
                e = 0;
                if (naif) {
                    chemin_courant = chemin_secours;
                    etoile = false;
                }
            }
        }

        ++s;
    }

    long long a = fichiers[document_depart];
    long long h = v - a;

    std::cout << "FIN " << s << '\n';
    std::cout << "CHEMIN_COURANT " << chemin_courant << '\n';
    std::cout << "ETOILE " << (etoile ? "OUI" : "NON") << '\n';
    std::cout << "DOCUMENT " << a << " SUR " << v << '\n';
    std::cout << "HORS_DOCUMENT " << h << '\n';

    return 0;
}