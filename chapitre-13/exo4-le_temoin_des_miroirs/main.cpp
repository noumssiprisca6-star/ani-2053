#include <iostream>
#include <string>

int main() {
    std::string kw_moteur;
    std::string mode;
    if (!(std::cin >> kw_moteur >> mode)) {
        return 1;
    }

    int n = 0;
    if (!(std::cin >> n)) {
        return 1;
    }

    const bool has_correction = (mode == "AVEC_CORRECTION");

    long long echecs = 0;
    long long aveugles = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long x = 0, y = 0, w = 0, h = 0;
        int fx = 0, fy = 0;

        if (!(std::cin >> nom >> x >> y >> w >> h >> fx >> fy)) {
            return 1;
        }

        long long base_u0 = x;
        long long base_v0 = y;
        long long base_u1 = x + w;
        long long base_v1 = y + h;

        long long expected_u0 = (fx != 0) ? base_u1 : base_u0;
        long long expected_u1 = (fx != 0) ? base_u0 : base_u1;
        long long expected_v0 = (fy != 0) ? base_v1 : base_v0;
        long long expected_v1 = (fy != 0) ? base_v0 : base_v1;

        long long out_u0 = has_correction ? expected_u0 : base_u0;
        long long out_v0 = has_correction ? expected_v0 : base_v0;
        long long out_u1 = has_correction ? expected_u1 : base_u1;
        long long out_v1 = has_correction ? expected_v1 : base_v1;

        std::string verdict;
        if (fx == 0 && fy == 0) {
            verdict = "AVEUGLE";
            ++aveugles;
        } else if (out_u0 == expected_u0 && out_v0 == expected_v0 &&
                   out_u1 == expected_u1 && out_v1 == expected_v1) {
            verdict = "OK";
        } else {
            verdict = "ECHEC";
            ++echecs;
        }

        std::cout << nom << ' '
                  << out_u0 << ' ' << out_v0 << ' '
                  << out_u1 << ' ' << out_v1 << ' '
                  << verdict << '\n';
    }

    std::cout << "ECHECS " << echecs << '\n';
    std::cout << "AVEUGLES " << aveugles << '\n';
    std::cout << "DEFAUT_PROUVE " << (echecs > 0 ? "OUI" : "NON") << '\n';

    return 0;
}