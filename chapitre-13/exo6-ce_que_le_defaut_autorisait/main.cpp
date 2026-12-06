#include <iostream>
#include <string>

int main() {
    std::string kw_fenetre;
    long long w = 0, h = 0;
    if (!(std::cin >> kw_fenetre >> w >> h)) {
        return 1;
    }

    std::string kw_vue, kw_zoom;
    long long cx = 0, cy = 0, z = 1;
    if (!(std::cin >> kw_vue >> cx >> cy >> kw_zoom >> z)) {
        return 1;
    }

    int n = 0;
    if (!(std::cin >> n)) {
        return 1;
    }

    const long long half_w = w / 2;
    const long long half_h = h / 2;

    auto project_x = [&](long long val) -> long long {
        return (val - cx) * z + half_w;
    };

    auto project_y = [&](long long val) -> long long {
        return (val - cy) * z + half_h;
    };

    long long repares = 0;
    long long casses = 0;
    long long intacts = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom, genre;
        long long x = 0, y = 0;
        if (!(std::cin >> nom >> genre >> x >> y)) {
            return 1;
        }

        long long px = project_x(x);
        long long py = project_y(y);

        long long given_x = x;
        long long given_y = y;
        long long want_x = x;
        long long want_y = y;

        if (genre == "MONDE") {
            given_x = x;
            given_y = y;
            want_x = px;
            want_y = py;
        } else if (genre == "MAIN") {
            given_x = px;
            given_y = py;
            want_x = px;
            want_y = py;
        } else if (genre == "ECRAN") {
            given_x = x;
            given_y = y;
            want_x = x;
            want_y = y;
        }

        const long long ax = given_x;
        const long long ay = given_y;
        const long long bx = project_x(given_x);
        const long long by = project_y(given_y);

        const bool ok_before = (ax == want_x && ay == want_y);
        const bool ok_after = (bx == want_x && by == want_y);

        std::string statut;
        if (ok_before && ok_after) {
            statut = "INTACT";
            ++intacts;
        } else if (!ok_before && ok_after) {
            statut = "REPARE";
            ++repares;
        } else {
            statut = "CASSE";
            ++casses;
        }

        std::cout << nom << " AVANT " << ax << ' ' << ay
                  << " APRES " << bx << ' ' << by
                  << ' ' << statut << '\n';
    }

    std::cout << "REPARES " << repares << '\n';
    std::cout << "CASSES " << casses << '\n';
    std::cout << "INTACTS " << intacts << '\n';

    return 0;
}