#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

bool coin_utilise_uv(const std::string& token) {
    const std::size_t first_slash = token.find('/');
    if (first_slash == std::string::npos) {
        return false;
    }
    const std::size_t second_slash = token.find('/', first_slash + 1);
    const std::size_t uv_len = (second_slash == std::string::npos)
                                 ? (token.size() - first_slash - 1)
                                 : (second_slash - first_slash - 1);
    return uv_len > 0;
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t sommets = 0;
    std::size_t uv = 0;
    std::size_t normales = 0;
    std::size_t faces = 0;
    std::size_t triangles = 0;
    bool uv_utilisees = false;
    std::vector<std::string> objets;

    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        std::istringstream iss(line);
        std::string tag;
        if (!(iss >> tag)) {
            continue;
        }

        if (tag == "v") {
            ++sommets;
        } else if (tag == "vt") {
            ++uv;
        } else if (tag == "vn") {
            ++normales;
        } else if (tag == "o") {
            std::string nom;
            if (iss >> nom) {
                objets.push_back(nom);
            }
        } else if (tag == "f") {
            std::size_t coins = 0;
            std::string token;
            while (iss >> token) {
                ++coins;
                if (coin_utilise_uv(token)) {
                    uv_utilisees = true;
                }
            }
            ++faces;
            if (coins >= 3) {
                triangles += coins - 2;
            }
        }
    }

    std::cout << "SOMMETS " << sommets << '\n';
    std::cout << "UV " << uv << '\n';
    std::cout << "NORMALES " << normales << '\n';
    std::cout << "FACES " << faces << '\n';
    std::cout << "TRIANGLES " << triangles << '\n';
    std::cout << "UV_UTILISEES " << (uv_utilisees ? "OUI" : "NON") << '\n';
    std::cout << "OBJETS " << objets.size();
    for (const std::string& nom : objets) {
        std::cout << ' ' << nom;
    }
    std::cout << '\n';

    return 0;
}