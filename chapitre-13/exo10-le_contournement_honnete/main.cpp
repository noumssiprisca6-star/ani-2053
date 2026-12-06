#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) {
        return 1;
    }

    long long descendre = 0;
    long long contourner = 0;
    long long chercher = 0;
    long long honnetes = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        std::string kw_droit, dr;
        std::string kw_temoin, te;
        std::string kw_genre, g;
        std::string kw_correction;
        long long c = 0;
        std::string kw_livraison;
        long long l = 0;
        std::string kw_fichiers;
        long long f = 0;
        std::string kw_commentaire, co;
        std::string kw_reversible, rv;
        std::string kw_retrait, rt;

        if (!(std::cin >> nom
                      >> kw_droit >> dr
                      >> kw_temoin >> te
                      >> kw_genre >> g
                      >> kw_correction >> c
                      >> kw_livraison >> l
                      >> kw_fichiers >> f
                      >> kw_commentaire >> co
                      >> kw_reversible >> rv
                      >> kw_retrait >> rt)) {
            return 1;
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

            std::string qualite;
            if (co == "NON") {
                qualite = "SILENCIEUX";
            } else if (f > 1 || rv == "NON") {
                qualite = "DEUXIEME_COUCHE";
            } else if (rt == "NON") {
                qualite = "SANS_RETRAIT";
            } else {
                qualite = "HONNETE";
                ++honnetes;
            }

            std::cout << ' ' << qualite;
        } else if (decision == "DESCENDRE") {
            ++descendre;
        } else if (decision == "CHERCHER") {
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