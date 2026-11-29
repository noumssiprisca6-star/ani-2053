#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string kw_warn;
    long long avant = 0;
    long long apres = 0;
    std::cin >> kw_warn >> avant >> apres;

    std::string kw_tests;
    long long total = 0;
    long long echecs = 0;
    std::cin >> kw_tests >> total >> echecs;

    std::string kw_cap;
    int h = 0;
    int w = 0;
    std::cin >> kw_cap >> h >> w;

    std::vector<std::string> cap_avant(static_cast<std::size_t>(h));
    for (int r = 0; r < h; ++r) {
        std::cin >> cap_avant[static_cast<std::size_t>(r)];
    }

    std::vector<std::string> cap_apres(static_cast<std::size_t>(h));
    for (int r = 0; r < h; ++r) {
        std::cin >> cap_apres[static_cast<std::size_t>(r)];
    }

    std::string kw_usage;
    std::string usage_etat;
    std::cin >> kw_usage >> usage_etat;

    long long cout_total = 0;
    bool casse = false;
    int preuve_cassee = 0;

    std::string res1;
    std::string res2;
    std::string res3;
    std::string res4;

    if (!casse) {
        cout_total += 30;
        if (apres <= avant) {
            res1 = "OK";
        } else {
            res1 = "ECHEC +" + std::to_string(apres - avant);
            casse = true;
            preuve_cassee = 1;
        }
    } else {
        res1 = "NON_JOUEE";
    }

    if (!casse) {
        cout_total += 60;
        if (total == 0) {
            res2 = "ECHEC AUCUN_TEST";
            casse = true;
            preuve_cassee = 2;
        } else if (echecs > 0) {
            res2 = "ECHEC " + std::to_string(echecs);
            casse = true;
            preuve_cassee = 2;
        } else {
            res2 = "OK " + std::to_string(total);
        }
    } else {
        res2 = "NON_JOUEE";
    }

    if (!casse) {
        cout_total += 180;
        long long diff = 0;
        int first_r = 0;
        int first_c = 0;
        for (int r = 0; r < h; ++r) {
            const std::string& a = cap_avant[static_cast<std::size_t>(r)];
            const std::string& b = cap_apres[static_cast<std::size_t>(r)];
            for (int c = 0; c < w; ++c) {
                if (a[static_cast<std::size_t>(c)] != b[static_cast<std::size_t>(c)]) {
                    ++diff;
                    if (first_r == 0) {
                        first_r = r + 1;
                        first_c = c + 1;
                    }
                }
            }
        }
        if (diff == 0) {
            res3 = "OK";
        } else {
            res3 = "ECHEC " + std::to_string(diff) + " " +
                   std::to_string(first_r) + " " + std::to_string(first_c);
            casse = true;
            preuve_cassee = 3;
        }
    } else {
        res3 = "NON_JOUEE";
    }

    if (!casse) {
        cout_total += 600;
        if (usage_etat == "RAS") {
            res4 = "OK";
        } else {
            res4 = "ECHEC";
            casse = true;
            preuve_cassee = 4;
        }
    } else {
        res4 = "NON_JOUEE";
    }

    std::cout << "1 COMPILATION " << res1 << '\n';
    std::cout << "2 TESTS " << res2 << '\n';
    std::cout << "3 CAPTURES " << res3 << '\n';
    std::cout << "4 USAGE " << res4 << '\n';
    std::cout << "COUT " << cout_total << '\n';
    if (casse) {
        std::cout << "VERDICT CASSE " << preuve_cassee << '\n';
    } else {
        std::cout << "VERDICT RIEN_CASSE\n";
    }

    return 0;
}