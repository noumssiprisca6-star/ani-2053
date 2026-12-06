#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

int main() {
    std::vector<std::string> declared_order;
    std::unordered_set<std::string> declared_set;
    std::unordered_map<std::string, std::string> first_write;
    std::unordered_set<std::string> direct_read;
    std::unordered_map<std::string, std::vector<std::string>> member_getters;
    std::unordered_set<std::string> called_getters;

    long long ignores = 0;
    std::string line;

    while (std::getline(std::cin, line)) {
        if (line.empty()) {
            continue;
        }

        std::istringstream iss(line);
        std::string lieu;
        std::string genre;
        if (!(iss >> lieu >> genre)) {
            continue;
        }

        if (genre == "COMMENTE") {
            ++ignores;
            continue;
        }

        if (genre == "DECL") {
            std::string m;
            if (iss >> m) {
                if (declared_set.insert(m).second) {
                    declared_order.push_back(m);
                }
            }
        } else if (genre == "ECRIT") {
            std::string m;
            if (iss >> m) {
                if (first_write.find(m) == first_write.end()) {
                    first_write[m] = lieu;
                }
            }
        } else if (genre == "LU") {
            std::string m;
            if (iss >> m) {
                direct_read.insert(m);
            }
        } else if (genre == "GETTER") {
            std::string g;
            std::string m;
            if (iss >> g >> m) {
                member_getters[m].push_back(g);
            }
        } else if (genre == "APPEL") {
            std::string g;
            if (iss >> g) {
                called_getters.insert(g);
            }
        }
    }

    long long morts = 0;

    for (const std::string& m : declared_order) {
        auto write_it = first_write.find(m);
        if (write_it == first_write.end()) {
            std::cout << m << " JAMAIS_ECRIT\n";
            continue;
        }

        bool is_read = (direct_read.find(m) != direct_read.end());
        if (!is_read) {
            auto getters_it = member_getters.find(m);
            if (getters_it != member_getters.end()) {
                for (const std::string& g : getters_it->second) {
                    if (called_getters.find(g) != called_getters.end()) {
                        is_read = true;
                        break;
                    }
                }
            }
        }

        if (is_read) {
            std::cout << m << " VIVANT\n";
        } else {
            ++morts;
            std::cout << m << " MORT " << write_it->second << '\n';
        }
    }

    std::cout << "MORTS " << morts << '\n';
    std::cout << "IGNORES " << ignores << '\n';

    return 0;
}