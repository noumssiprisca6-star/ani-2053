#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_set>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t elements = 0;
    std::uint64_t taille = 0;
    if (!(std::cin >> elements >> taille)) {
        return 0;
    }

    int m = 0;
    if (!(std::cin >> m)) {
        return 0;
    }

    std::uint64_t total_inverse = 0;
    std::uint64_t total_instantane = 0;
    std::uint64_t plus_cheres = 0;
    std::unordered_set<std::string> genres_vus;

    for (int i = 0; i < m; ++i) {
        std::string op;
        std::cin >> op;

        std::uint64_t k = 0;
        std::uint64_t cout_inverse = 0;

        if (op == "DEPLACER") {
            std::cin >> k;
            cout_inverse = 8ULL + 4ULL * k;
        } else if (op == "TOURNER") {
            std::cin >> k;
            cout_inverse = 4ULL + 4ULL * k;
        } else if (op == "REORDONNER") {
            cout_inverse = 8ULL;
        } else if (op == "SUPPRIMER") {
            std::cin >> k;
            cout_inverse = k * (taille + 4ULL);
        } else if (op == "RANGER") {
            std::cin >> k;
            cout_inverse = 12ULL * k;
        } else if (op == "AJOUTER") {
            std::cin >> k;
            cout_inverse = 4ULL * k;
        }

        const std::uint64_t cout_instantane = elements * taille;
        const bool inverse_moins_cher = cout_inverse < cout_instantane;
        const char* retenu = inverse_moins_cher ? "INVERSE" : "INSTANTANE";

        std::cout << op
                  << " INVERSE " << cout_inverse
                  << " INSTANTANE " << cout_instantane
                  << " RETENU " << retenu << '\n';

        total_inverse += cout_inverse;
        total_instantane += cout_instantane;
        if (!inverse_moins_cher) {
            ++plus_cheres;
        }
        genres_vus.insert(op);

        if (op == "SUPPRIMER") {
            elements = (k <= elements) ? (elements - k) : 0ULL;
        } else if (op == "AJOUTER") {
            elements += k;
        }
    }

    std::cout << "TOTAL_INVERSE " << total_inverse << '\n';
    std::cout << "TOTAL_INSTANTANE " << total_instantane << '\n';
    std::cout << "INVERSES_A_ECRIRE " << genres_vus.size() << '\n';
    std::cout << "PLUS_CHERES " << plus_cheres << '\n';
    std::cout << "ELEMENTS " << elements << '\n';

    return 0;
}