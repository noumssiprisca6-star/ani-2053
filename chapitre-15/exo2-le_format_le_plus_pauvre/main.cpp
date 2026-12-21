#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t binaires = 0;
    std::uint64_t textes = 0;
    std::uint64_t sommets_total = 0;

    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        std::istringstream iss(line);
        std::string kind;
        if (!(iss >> kind)) {
            continue;
        }

        if (kind == "FICHIER") {
            std::string nom;
            std::uint64_t taille = 0;
            std::uint64_t n = 0;
            if (iss >> nom >> taille >> n) {
                const std::uint64_t expected = 84ULL + 50ULL * n;
                if (taille >= 84ULL && taille == expected) {
                    const std::uint64_t s = 3ULL * n;
                    std::cout << nom << " BINAIRE " << n << " TRIANGLES " << s << " SOMMETS\n";
                    ++binaires;
                    sommets_total += s;
                } else {
                    std::cout << nom << " TEXTE\n";
                    ++textes;
                }
            }
        } else if (kind == "EXPORT") {
            std::string nom;
            std::uint64_t t = 0;
            if (iss >> nom >> t) {
                const std::uint64_t x = 84ULL + 50ULL * t;
                std::cout << nom << " TAILLE " << x << '\n';
            }
        } else if (kind == "SOURCE") {
            std::vector<std::string> garde;
            std::vector<std::string> perdu;
            std::string prop;
            while (iss >> prop) {
                if (prop == "POSITION" || prop == "NORMALE") {
                    garde.push_back(prop);
                } else {
                    perdu.push_back(prop);
                }
            }

            std::cout << "GARDE";
            if (garde.empty()) {
                std::cout << " AUCUNE";
            } else {
                for (const std::string& p : garde) {
                    std::cout << ' ' << p;
                }
            }
            std::cout << '\n';

            std::cout << "PERDU";
            if (perdu.empty()) {
                std::cout << " AUCUNE";
            } else {
                for (const std::string& p : perdu) {
                    std::cout << ' ' << p;
                }
            }
            std::cout << '\n';
        }
    }

    std::cout << "BINAIRES " << binaires << '\n';
    std::cout << "TEXTES " << textes << '\n';
    std::cout << "SOMMETS " << sommets_total << '\n';

    return 0;
}