#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string kw_texture;
    int w = 0;
    int h = 0;
    if (!(std::cin >> kw_texture >> w >> h)) {
        return 1;
    }

    std::vector<std::vector<long long>> tex(h, std::vector<long long>(w, 0));
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            if (!(std::cin >> tex[y][x])) {
                return 1;
            }
        }
    }

    int k = 0;
    if (!(std::cin >> k)) {
        return 1;
    }

    long long aveugles = 0;
    long long echecs = 0;

    for (int t = 0; t < k; ++t) {
        std::string nom;
        std::string flip;
        if (!(std::cin >> nom >> flip)) {
            return 1;
        }

        std::vector<std::vector<long long>> actual(h, std::vector<long long>(w, 0));
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                if (!(std::cin >> actual[y][x])) {
                    return 1;
                }
            }
        }

        const bool flip_x = (flip == "X" || flip == "XY");
        const bool flip_y = (flip == "Y" || flip == "XY");

        std::vector<std::vector<long long>> expected(h, std::vector<long long>(w, 0));
        bool has_dist = false;
        int dist_x = 0;
        int dist_y = 0;
        long long attendu = 0;

        for (int y = 0; y < h; ++y) {
            const int src_y = flip_y ? (h - 1 - y) : y;
            for (int x = 0; x < w; ++x) {
                const int src_x = flip_x ? (w - 1 - x) : x;
                expected[y][x] = tex[src_y][src_x];
                if (!has_dist && expected[y][x] != tex[y][x]) {
                    has_dist = true;
                    dist_x = x;
                    dist_y = y;
                    attendu = expected[y][x];
                }
            }
        }

        if (!has_dist) {
            ++aveugles;
            std::cout << nom << " AVEUGLE\n";
            continue;
        }

        long long diff_count = 0;
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                if (actual[y][x] != expected[y][x]) {
                    ++diff_count;
                }
            }
        }

        if (diff_count == 0) {
            std::cout << nom << " PIXEL " << dist_x << ' ' << dist_y
                      << " ATTENDU " << attendu << " OK\n";
        } else {
            ++echecs;
            std::cout << nom << " PIXEL " << dist_x << ' ' << dist_y
                      << " ATTENDU " << attendu << " ECHEC " << diff_count << '\n';
        }
    }

    std::cout << "AVEUGLES " << aveugles << '\n';
    std::cout << "ECHECS " << echecs << '\n';

    return 0;
}