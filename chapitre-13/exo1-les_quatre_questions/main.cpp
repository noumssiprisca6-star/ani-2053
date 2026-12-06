#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string label;
    long long c1 = 0;
    long long c2 = 0;
    long long c3 = 0;
    long long c4 = 0;

    if (!(std::cin >> label >> c1 >> c2 >> c3 >> c4)) {
        return 1;
    }

    int n = 0;
    if (!(std::cin >> n)) {
        return 1;
    }

    long long chez_vous_count = 0;
    long long en_dessous_count = 0;
    long long total_minutes = 0;
    std::vector<std::string> over_one_hour;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        std::string kw_arrive, a;
        std::string kw_lu, l;
        std::string kw_ailleurs, e;
        std::string kw_temoin, t;

        if (!(std::cin >> nom >> kw_arrive >> a >> kw_lu >> l >> kw_ailleurs >> e >> kw_temoin >> t)) {
            return 1;
        }

        std::string etage;
        int q = 0;
        long long m = 0;

        if (a == "NON") {
            q = 1;
            m = c1;
            etage = "CHEZ_VOUS";
        } else if (l == "NON") {
            q = 2;
            m = c1 + c2;
            etage = "EN_DESSOUS";
        } else if (e == "ECHOUE") {
            q = 3;
            m = c1 + c2 + c3;
            etage = "EN_DESSOUS";
        } else {
            q = 4;
            m = c1 + c2 + c3 + c4;
            if (t == "REPRODUIT") {
                etage = "EN_DESSOUS";
            } else {
                etage = "CHEZ_VOUS";
            }
        }

        if (etage == "CHEZ_VOUS") {
            ++chez_vous_count;
        } else {
            ++en_dessous_count;
        }

        total_minutes += m;
        if (m > 60) {
            over_one_hour.push_back(nom);
        }

        std::cout << nom << ' ' << etage << ' ' << q << ' ' << m << '\n';
    }

    std::cout << "CHEZ_VOUS " << chez_vous_count << '\n';
    std::cout << "EN_DESSOUS " << en_dessous_count << '\n';
    std::cout << "MINUTES " << total_minutes << '\n';
    std::cout << "PLUS_D_UNE_HEURE";
    if (over_one_hour.empty()) {
        std::cout << " AUCUN\n";
    } else {
        for (const std::string& name : over_one_hour) {
            std::cout << ' ' << name;
        }
        std::cout << '\n';
    }

    return 0;
}