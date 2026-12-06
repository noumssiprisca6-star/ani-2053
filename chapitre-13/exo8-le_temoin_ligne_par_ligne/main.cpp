#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct LineInfo {
    int num = 0;
    std::string auteur;
    std::vector<int> deps;
    std::string texte;
};

int main() {
    std::string kw_defaut;
    int r = 0;
    if (!(std::cin >> kw_defaut >> r)) {
        return 1;
    }

    std::vector<int> defect_lines(r);
    for (int i = 0; i < r; ++i) {
        if (!(std::cin >> defect_lines[i])) {
            return 1;
        }
    }

    int n = 0;
    if (!(std::cin >> n)) {
        return 1;
    }

    std::string dummy;
    std::getline(std::cin, dummy);

    std::vector<LineInfo> lines(n + 1);
    for (int i = 0; i < n; ++i) {
        std::string raw;
        if (!std::getline(std::cin, raw)) {
            return 1;
        }
        if (!raw.empty() && raw.back() == '\r') {
            raw.pop_back();
        }

        std::istringstream iss(raw);
        LineInfo info;
        int d = 0;
        if (!(iss >> info.num >> info.auteur >> d)) {
            return 1;
        }

        info.deps.resize(d);
        for (int j = 0; j < d; ++j) {
            if (!(iss >> info.deps[j])) {
                return 1;
            }
        }

        if (iss.peek() == ' ') {
            iss.get();
        }
        std::getline(iss, info.texte);

        lines[info.num] = std::move(info);
    }

    std::vector<bool> kept(n + 1, true);
    std::vector<bool> is_decisive(n + 1, false);
    long long essais = 0;
    long long refus = 0;

    for (int k = n; k >= 1; --k) {
        if (!kept[k]) {
            continue;
        }

        ++essais;
        kept[k] = false;

        bool compiles = true;
        for (int idx = 1; idx <= n; ++idx) {
            if (!kept[idx]) {
                continue;
            }
            for (int dep : lines[idx].deps) {
                if (dep >= 1 && dep <= n && !kept[dep]) {
                    compiles = false;
                    break;
                }
            }
            if (!compiles) {
                break;
            }
        }

        if (!compiles) {
            kept[k] = true;
            ++refus;
            continue;
        }

        bool defect_present = true;
        for (int dl : defect_lines) {
            if (dl < 1 || dl > n || !kept[dl]) {
                defect_present = false;
                break;
            }
        }

        if (!defect_present) {
            kept[k] = true;
            is_decisive[k] = true;
        }
    }

    long long kept_count = 0;
    for (int i = 1; i <= n; ++i) {
        if (kept[i]) {
            ++kept_count;
            std::cout << i << ' ' << lines[i].texte << '\n';
        }
    }

    std::cout << "LIGNES " << kept_count << '\n';
    std::cout << "ESSAIS " << essais << '\n';
    std::cout << "REFUS " << refus << '\n';
    std::cout << "DECISIVES";
    for (int i = 1; i <= n; ++i) {
        if (is_decisive[i]) {
            std::cout << ' ' << i;
        }
    }
    std::cout << '\n';

    int smallest_app_decisive = -1;
    for (int i = 1; i <= n; ++i) {
        if (is_decisive[i] && lines[i].auteur == "APP") {
            smallest_app_decisive = i;
            break;
        }
    }

    if (smallest_app_decisive != -1) {
        std::cout << "VERDICT REGARDEZ_LIGNE " << smallest_app_decisive << '\n';
    } else {
        std::cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }

    return 0;
}