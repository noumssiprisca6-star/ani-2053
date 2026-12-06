#include <iostream>
#include <string>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    long long descendre = 0;
    long long contourner = 0;
    long long chercher = 0;
    long long honnetes = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        std::string k_dr, dr;
        std::string k_te, te;
        std::string k_g, g;
        std::string k_c;
        long long c = 0;
        std::string k_l;
        long long l = 0;
        std::string k_f;
        long long f = 0;
        std::string k_co, co;
        std::string k_rv, rv;
        std::string k_rt, rt;

        if (!(std::cin >> nom
                      >> k_dr >> dr
                      >> k_te >> te
                      >> k_g >> g
                      >> k_c >> c
                      >> k_l >> l
                      >> k_f >> f
                      >> k_co >> co
                      >> k_rv >> rv
                      >> k_rt >> rt)) {
            break;
        }

        std::string decision;
        if (dr == "NON") {
            decision = "CONTOURNER";
        } else if (te == "NON") {
            decision = "CHERCHER";
        } else if (c > l) {
            decision = "CONTOURNER_ET_TICKET";
        } else {
            decision = "DESCENDRE";
        }

        std::cout << nom << ' ' << decision;

        if (decision == "CONTOURNER" || decision == "CONTOURNER_ET_TICKET") {
            ++contourner;
            if (co == "NON") {
                std::cout << " SILENCIEUX";
            } else if (f > 1 || rv == "NON") {
                std::cout << " DEUXIEME_COUCHE";
            } else if (rt == "NON") {
                std::cout << " SANS_RETRAIT";
            } else {
                std::cout << " HONNETE";
                ++honnetes;
            }
        } else if (decision == "DESCENDRE") {
            ++descendre;
        } else {
            ++chercher;
        }

        if (decision != "CHERCHER" && g == "CONCEPTION") {
            std::cout << " ANNONCER";
        }

        std::cout << '\n';
    }

    std::cout << "DESCENDRE " << descendre << '\n';
    std::cout << "CONTOURNER " << contourner << '\n';
    std::cout << "CHERCHER " << chercher << '\n';
    std::cout << "HONNETES " << honnetes << '\n';

    return 0;
}