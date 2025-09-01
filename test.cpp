#include <bits/stdc++.h>
#include "json.hpp"
using json = nlohmann::json;
using namespace std;

// convert value from given base to decimal
long long convertToDecimal(const std::string& value, int base) {
    try {
        return std::stoll(value, nullptr, base);
    } catch (const std::out_of_range& e) {
        std::cerr << "⚠️ Warning: number too large, skipping -> " << value << "\n";
        return 0;  // fallback
    } catch (const std::invalid_argument& e) {
        std::cerr << "⚠️ Warning: invalid number -> " << value << "\n";
        return 0;  // fallback
    }
}


int main() {
    ifstream file("input.json");
    json data;
    file >> data;

    int n = data["keys"]["n"];
    int k = data["keys"]["k"];

    vector<long long> roots;
    for (auto& el : data.items()) {
        if (el.key() == "keys") continue;
        int base = stoi(el.value()["base"].get<string>());
        string value = el.value()["value"].get<string>();
        long long root = convertToDecimal(value, base);
        roots.push_back(root);
    }

    cout << "Extracted Roots (decimal): ";
    for (auto r : roots) cout << r << " ";
    cout << endl;

    // take first k roots
    vector<long long> chosen(roots.begin(), roots.begin() + k);

    cout << "Using first " << k << " roots: ";
    for (auto r : chosen) cout << r << " ";
    cout << endl;

    // build polynomial (coeff expansion)
    vector<long long> coeffs = {1}; // start with 1
    for (auto r : chosen) {
        vector<long long> newCoeffs(coeffs.size() + 1, 0);
        for (size_t i = 0; i < coeffs.size(); i++) {
            newCoeffs[i]     -= coeffs[i] * r; // constant term
            newCoeffs[i + 1] += coeffs[i];     // x term
        }
        coeffs = newCoeffs;
    }

    cout << "Polynomial coefficients: ";
    for (auto c : coeffs) cout << c << " ";
    cout << endl;

    return 0;
}
