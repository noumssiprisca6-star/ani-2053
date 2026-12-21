#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t taille = 0;
    std::uint64_t profondeur = 0;
    std::uint64_t budget = 0;
    if (!(std::cin >> taille >> profondeur >> budget)) {
        return 0;
    }

    const std::uint64_t par_element = taille * profondeur;
    const std::uint64_t seuil = (par_element > 0ULL) ? (budget / par_element) : 0ULL;
    const std::uint64_t mib = 1048576ULL;

    std::uint64_t planches = 0;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        std::istringstream iss(line);
        std::uint64_t n = 0;
        if (!(iss >> n)) {
            continue;
        }

        const std::uint64_t cout = taille * n * profondeur;
        const std::uint64_t centiemes = (cout * 100ULL + mib / 2ULL) / mib;
        const std::uint64_t partie_entiere = centiemes / 100ULL;
        const std::uint64_t partie_decimale = centiemes % 100ULL;
        const char* verdict = (cout <= budget) ? "INSTANTANE" : "INVERSE";

        std::cout << n << " COUT " << cout << " MIO " << partie_entiere << '.';
        if (partie_decimale < 10ULL) {
            std::cout << '0';
        }
        std::cout << partie_decimale << " VERDICT " << verdict << '\n';
        ++planches;
    }

    std::cout << "PLANCHES " << planches << '\n';
    std::cout << "PAR_ELEMENT " << par_element << '\n';
    std::cout << "SEUIL " << seuil << '\n';

    return 0;
}