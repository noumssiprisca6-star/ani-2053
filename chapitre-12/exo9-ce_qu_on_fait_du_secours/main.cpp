#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long proposes = 0;
    long long effaces = 0;
    long long lecture_seule = 0;

    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        std::istringstream iss(line);
        std::string nom, kw_doc, d_str, kw_sec, b_str, kw_ver, v;
        if (!(iss >> nom >> kw_doc >> d_str >> kw_sec >> b_str >> kw_ver >> v)) {
            continue;
        }

        if (v == "PRIS") {
            std::cout << nom << " LECTURE_SEULE\n";
            ++lecture_seule;
        } else if (b_str == "-") {
            if (d_str != "-") {
                std::cout << nom << " OUVRIR_DOCUMENT\n";
            } else {
                std::cout << nom << " PLANCHE_VIDE\n";
            }
        } else if (d_str == "-") {
            std::cout << nom << " PROPOSER SANS_NOM\n";
            ++proposes;
        } else {
            long long d = std::stoll(d_str);
            long long b = std::stoll(b_str);
            if (b <= d) {
                std::cout << nom << " EFFACER_SECOURS\n";
                ++effaces;
            } else {
                long long diff = b - d;
                long long minutes = diff / 60;
                long long secondes = diff % 60;
                std::cout << nom << " PROPOSER " << minutes << ':'
                          << std::setw(2) << std::setfill('0') << secondes
                          << '\n';
                ++proposes;
            }
        }
    }

    std::cout << "PROPOSES " << proposes << '\n';
    std::cout << "EFFACES " << effaces << '\n';
    std::cout << "LECTURE_SEULE " << lecture_seule << '\n';

    return 0;
}