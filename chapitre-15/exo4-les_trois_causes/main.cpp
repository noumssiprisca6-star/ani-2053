#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    int format_count = 0;
    int exportateur_count = 0;
    int chargeur_count = 0;
    int inexplique_count = 0;
    int a_verifier_count = 0;
    int questions_total = 0;
    int chargeur_hors_de_cause = 0;

    for (int i = 0; i < n; ++i) {
        std::string propriete;
        std::string r1;
        std::string r2;
        std::string r3;
        std::cin >> propriete >> r1 >> r2 >> r3;

        std::string cause;
        std::string action;
        int q = 0;

        if (r1 != "OUI") {
            q = 1;
            if (r1 == "NON") {
                cause = "FORMAT";
                action = "CHANGER_DE_FORMAT";
                ++format_count;
                ++chargeur_hors_de_cause;
            } else {
                cause = "A_VERIFIER";
                action = "LIRE_LA_NORME";
                ++a_verifier_count;
            }
        } else if (r2 != "OUI") {
            q = 2;
            if (r2 == "NON") {
                cause = "EXPORTATEUR";
                action = "PARLER_A_L_ARTISTE";
                ++exportateur_count;
                ++chargeur_hors_de_cause;
            } else {
                cause = "A_VERIFIER";
                action = "OUVRIR_LES_OCTETS";
                ++a_verifier_count;
            }
        } else if (r3 != "OUI") {
            q = 3;
            if (r3 == "NON") {
                cause = "CHARGEUR";
                action = "CORRIGER_LE_CHARGEUR";
                ++chargeur_count;
            } else {
                cause = "A_VERIFIER";
                action = "LIRE_LE_CHARGEUR";
                ++a_verifier_count;
            }
        } else {
            q = 3;
            cause = "INEXPLIQUE";
            action = "CHERCHER_AILLEURS";
            ++inexplique_count;
        }

        questions_total += q;
        std::cout << propriete << ' ' << cause << ' ' << action << ' ' << q << '\n';
    }

    std::cout << "FORMAT " << format_count << '\n';
    std::cout << "EXPORTATEUR " << exportateur_count << '\n';
    std::cout << "CHARGEUR " << chargeur_count << '\n';
    std::cout << "INEXPLIQUE " << inexplique_count << '\n';
    std::cout << "A_VERIFIER " << a_verifier_count << '\n';
    std::cout << "QUESTIONS " << questions_total << '\n';
    std::cout << "CHARGEUR_HORS_DE_CAUSE " << chargeur_hors_de_cause << '\n';

    return 0;
}