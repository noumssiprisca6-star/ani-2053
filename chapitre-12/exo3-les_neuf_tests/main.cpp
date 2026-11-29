#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct Faults {
    bool sans_salete = false;
    bool depuis_modif = false;
    bool saved_garde_temps = false;
    bool saved_garde_salete = false;
    bool strict = false;
    bool zero_ignore = false;
    bool negatif_compte = false;
    bool secours_fixe = false;
    bool secours_est_doc = false;
    bool sans_nom_vide = false;

    bool has_any() const {
        return sans_salete || depuis_modif || saved_garde_temps ||
               saved_garde_salete || strict || zero_ignore ||
               negatif_compte || secours_fixe || secours_est_doc ||
               sans_nom_vide;
    }
};

class Component {
public:
    Component(long long intervalle, const Faults& faults)
        : intervalle_(intervalle), faults_(faults) {}

    void touch() {
        change_ = true;
        if (faults_.depuis_modif) {
            elapsed_ = 0;
        }
    }

    bool tick(long long d) {
        if (faults_.zero_ignore && d <= 0) {
            return false;
        }
        if (d > 0 || (faults_.negatif_compte && d < 0)) {
            elapsed_ += d;
        }
        bool ok_change = faults_.sans_salete ? true : change_;
        bool ok_temps = faults_.strict ? (elapsed_ > intervalle_)
                                       : (elapsed_ >= intervalle_);
        return ok_change && ok_temps;
    }

    void saved() {
        if (!faults_.saved_garde_salete) {
            change_ = false;
        }
        if (!faults_.saved_garde_temps) {
            elapsed_ = 0;
        }
    }

    std::string secours(const std::string& doc) const {
        if (faults_.secours_fixe) {
            return "secours.nkref.auto";
        }
        if (faults_.secours_est_doc) {
            return doc;
        }
        if (faults_.sans_nom_vide) {
            return doc.empty() ? "" : (doc + ".auto");
        }
        return doc.empty() ? "planche-sans-nom.nkref.auto" : (doc + ".auto");
    }

private:
    long long intervalle_;
    Faults faults_;
    long long elapsed_ = 0;
    bool change_ = false;
};

bool starts_with(const std::string& value, const std::string& prefix) {
    return value.size() >= prefix.size() &&
           value.compare(0, prefix.size(), prefix) == 0;
}

std::vector<int> run_tests(const Faults& faults) {
    std::vector<int> failed;

    {
        Component c(60, faults);
        bool any_true = false;
        for (int i = 0; i < 3600; ++i) {
            if (c.tick(1)) {
                any_true = true;
            }
        }
        if (any_true) {
            failed.push_back(1);
        }
    }

    {
        Component c(60, faults);
        c.touch();
        bool any_true_59 = false;
        for (int i = 0; i < 59; ++i) {
            if (c.tick(1)) {
                any_true_59 = true;
            }
        }
        if (any_true_59) {
            failed.push_back(2);
        }
        if (!c.tick(1)) {
            failed.push_back(3);
        }
    }

    {
        Component c(60, faults);
        c.touch();
        for (int i = 0; i < 60; ++i) {
            c.tick(1);
        }
        c.saved();
        bool any_true_120 = false;
        for (int i = 0; i < 120; ++i) {
            if (c.tick(1)) {
                any_true_120 = true;
            }
        }
        if (any_true_120) {
            failed.push_back(4);
        }
        c.touch();
        if (!c.tick(0)) {
            failed.push_back(5);
        }
    }

    {
        Component c(10, faults);
        c.touch();
        c.saved();
        bool any_true_100 = false;
        for (int i = 0; i < 100; ++i) {
            if (c.tick(1)) {
                any_true_100 = true;
            }
        }
        if (any_true_100) {
            failed.push_back(6);
        }
    }

    {
        Component c(60, faults);
        const std::string doc = "D:/planches/personnages.nkref";
        std::string res = c.secours(doc);
        if (res == doc) {
            failed.push_back(7);
        }
        if (!starts_with(res, doc)) {
            failed.push_back(8);
        }
        if (c.secours("").empty()) {
            failed.push_back(9);
        }
    }

    return failed;
}

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long detectes = 0;
    long long non_detectes = 0;
    std::vector<std::string> angle_mort;

    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        std::istringstream iss(line);
        std::string nom;
        if (!(iss >> nom)) {
            continue;
        }

        Faults faults;
        std::string token;
        while (iss >> token) {
            if (token == "AUCUN") {
                continue;
            } else if (token == "SANS_SALETE") {
                faults.sans_salete = true;
            } else if (token == "DEPUIS_MODIF") {
                faults.depuis_modif = true;
            } else if (token == "SAVED_GARDE_TEMPS") {
                faults.saved_garde_temps = true;
            } else if (token == "SAVED_GARDE_SALETE") {
                faults.saved_garde_salete = true;
            } else if (token == "STRICT") {
                faults.strict = true;
            } else if (token == "ZERO_IGNORE") {
                faults.zero_ignore = true;
            } else if (token == "NEGATIF_COMPTE") {
                faults.negatif_compte = true;
            } else if (token == "SECOURS_FIXE") {
                faults.secours_fixe = true;
            } else if (token == "SECOURS_EST_DOC") {
                faults.secours_est_doc = true;
            } else if (token == "SANS_NOM_VIDE") {
                faults.sans_nom_vide = true;
            }
        }

        std::vector<int> failed = run_tests(faults);
        if (failed.empty()) {
            std::cout << nom << " PASSE\n";
            if (faults.has_any()) {
                ++non_detectes;
                angle_mort.push_back(nom);
            }
        } else {
            std::cout << nom << " ECHOUE";
            for (int test_num : failed) {
                std::cout << ' ' << test_num;
            }
            std::cout << '\n';
            if (faults.has_any()) {
                ++detectes;
            }
        }
    }

    std::cout << "DETECTES " << detectes << '\n';
    std::cout << "NON_DETECTES " << non_detectes << '\n';
    std::cout << "ANGLE_MORT";
    if (angle_mort.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& name : angle_mort) {
            std::cout << ' ' << name;
        }
    }
    std::cout << '\n';

    return 0;
}