#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <regex>
#include <algorithm>
#include <cctype>

using namespace std;

string Mazosios(const string& s) {
    string rez = s;
    for (size_t i = 0; i < rez.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(rez[i]);
        if (c >= 'A' && c <= 'Z') {
            rez[i] = static_cast<char>(c + ('a' - 'A'));
        }
    }
    const vector<pair<string,string>> lt = {
        {"Ą","ą"}, {"Č","č"}, {"Ę","ę"}, {"Ė","ė"},
        {"Į","į"}, {"Š","š"}, {"Ų","ų"}, {"Ū","ū"}, {"Ž","ž"}
    };
    for (const auto& p : lt) {
        size_t pos = 0;
        while ((pos = rez.find(p.first, pos)) != string::npos) {
            rez.replace(pos, p.first.size(), p.second);
            pos += p.second.size();
        }
    }
    return rez;
}

string Skiryba(const string& z) {
    size_t pradzia = 0, pabaiga = z.size();
    while (pradzia < pabaiga) {
        unsigned char c = static_cast<unsigned char>(z[pradzia]);
        if (c >= 128 || isalnum(c)) break;
        ++pradzia;
    }
    while (pabaiga > pradzia) {
        unsigned char c = static_cast<unsigned char>(z[pabaiga - 1]);
        if (c >= 128 || isalnum(c)) break;
        --pabaiga;
    }
    return z.substr(pradzia, pabaiga - pradzia);
}

int main() {
    string FailoPavadinimas = "tekstas.txt";
    ifstream in(FailoPavadinimas);

    if (!in) {
        cerr << "Nepavyko atidaryti failo " << FailoPavadinimas << "\n";
        return 1;
    }

    map<string, int> ZodziuKiekiai;
    map<string, vector<int>> CrossReference;

    regex urlRegex(R"((https?://[^\s]+|www\.[^\s]+|[a-zA-Z0-9\-]+\.(?:lt|com|org|net|xyz|edu|gov|eu|info)(?:/[^\s]*)?))", regex::icase);
    vector<string> RastiURL;

    string eilute;
    int eilutesNr = 0;

    while (getline(in, eilute)) {
        ++eilutesNr;

        auto begin = sregex_iterator(eilute.begin(), eilute.end(), urlRegex);
        auto end = sregex_iterator();
        for (auto it = begin; it != end; ++it) {
            string url = it->str();

            while (!url.empty()) {
                char c = url.back();
                if (c == '.' || c == ',' || c == ';' || c == ':' || c == ')' || c == ']' || c == '}')
                    url.pop_back();
                else break;
            }
            if (!url.empty()) RastiURL.push_back(url);
        }

        istringstream iss(eilute);
        string zodis;
        while (iss >> zodis) {
            zodis = Skiryba(zodis);
            if (zodis.empty() || zodis.size() <= 1) continue;
            zodis = Mazosios(zodis);

            ZodziuKiekiai[zodis]++;
            auto& EiluciuSarasas = CrossReference[zodis];
            if (EiluciuSarasas.empty() || EiluciuSarasas.back() != eilutesNr) {
                EiluciuSarasas.push_back(eilutesNr);
            }
        }
    }

    ofstream out("rezultatai.txt");
    out << "=== ZODZIAI,KURIE PASIKARTOJA DAUGIAU NEI 1 KARTA ===\n";
    out << "Žodis | Kiekis\n";
    out << "----------------\n";
    for (const auto& p : ZodziuKiekiai) {
        if (p.second > 1) {
            out << p.first << " | " << p.second << "\n";
        }
    }

    out << "\n=== CROSS-REFERENCE LENTELE (eiluciu numeriai) ===\n";
    out << "Žodis | Kiekis | Eilutės\n";
    out << "-----------------------------------\n";
    for (const auto& p : CrossReference) {
        if (p.second.size() > 1 || ZodziuKiekiai[p.first] > 1) {
            out << p.first << " | " << ZodziuKiekiai[p.first] << " | ";
            for (size_t i = 0; i < p.second.size(); ++i) {
                out << p.second[i];
                if (i + 1 < p.second.size()) out << ", ";
            }
            out << "\n";
        }
    }

    out << "\n=== RASTI URL ===\n";
    for (const auto& u : RastiURL) {
        out << u << "\n";
    }

    out.close();

    cout << "Rasti URL adresai:\n";
    for (const auto& u : RastiURL) {
        cout << " - " << u << "\n";
    }

    cout << "\nRezultatai irasyti i rezultatai.txt\n";
    return 0;
}
