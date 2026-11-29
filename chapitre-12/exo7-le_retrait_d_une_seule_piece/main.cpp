#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct PatchStats {
    std::string nom;
    long long lignes = 0;
    long long contacts = 0;
    long long touchees = 0;
    long long risque = 0;
    std::string verdict;
};

std::string trim_cr(std::string s) {
    if (!s.empty() && s.back() == '\r') {
        s.pop_back();
    }
    return s;
}

std::string first_non_space(const std::string& line) {
    std::size_t i = 0;
    while (i < line.size() && (line[i] == ' ' || line[i] == '\t')) {
        ++i;
    }
    if (i >= line.size()) {
        return "";
    }
    return line.substr(i);
}

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<PatchStats> patches;
    bool has_patch = false;
    bool current_is_existing = false;
    bool in_change_block = false;

    auto close_block = [&]() {
        in_change_block = false;
    };

    auto finalize_patch = [&]() {
        if (!has_patch) {
            return;
        }
        close_block();
        PatchStats& p = patches.back();
        p.risque = p.contacts + p.touchees;
        p.verdict = (p.touchees == 0) ? "AJOUT" : "MODIFICATION";
    };

    std::string raw_line;
    while (std::getline(std::cin, raw_line)) {
        std::string line = trim_cr(raw_line);
        if (line.empty()) {
            continue;
        }

        std::istringstream iss(line);
        std::string first;
        if (!(iss >> first)) {
            continue;
        }

        if (first == "PATCH") {
            finalize_patch();
            std::string patch_name;
            iss >> patch_name;
            PatchStats p;
            p.nom = patch_name;
            patches.push_back(p);
            has_patch = true;
            current_is_existing = false;
            in_change_block = false;
        } else if (first == "FICHIER") {
            close_block();
            std::string file_name, mode;
            iss >> file_name >> mode;
            current_is_existing = (mode == "EXISTANT");
            in_change_block = false;
        } else if (has_patch) {
            std::string trimmed = first_non_space(line);
            if (trimmed.empty()) {
                continue;
            }
            char sign = trimmed[0];
            PatchStats& p = patches.back();
            if (sign == '+') {
                ++p.lignes;
                if (current_is_existing && !in_change_block) {
                    ++p.contacts;
                    in_change_block = true;
                }
            } else if (sign == '-') {
                ++p.lignes;
                if (current_is_existing) {
                    ++p.touchees;
                    if (!in_change_block) {
                        ++p.contacts;
                        in_change_block = true;
                    }
                }
            } else if (sign == '=') {
                close_block();
            }
        }
    }

    finalize_patch();

    if (patches.empty()) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::size_t best_safe = 0;
    std::size_t best_short = 0;
    for (std::size_t i = 1; i < patches.size(); ++i) {
        if (patches[i].risque < patches[best_safe].risque) {
            best_safe = i;
        }
        if (patches[i].lignes < patches[best_short].lignes) {
            best_short = i;
        }
    }

    for (const PatchStats& p : patches) {
        std::cout << p.nom
                  << " LIGNES " << p.lignes
                  << " CONTACTS " << p.contacts
                  << " TOUCHEES " << p.touchees
                  << " RISQUE " << p.risque
                  << " VERDICT " << p.verdict << '\n';
    }

    std::cout << "LE_PLUS_SUR " << patches[best_safe].nom << '\n';
    std::cout << "LE_PLUS_COURT " << patches[best_short].nom << '\n';

    return 0;
}