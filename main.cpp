#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

struct Filmas {
    int id;
    string pavadinimas;
    int metai;
    string zanras;
    double ivertinimas;
};

int skaitytiInt(string tekstas) {
    int x;

    while (true) {
        cout << tekstas;
        cin >> x;

        if (!cin.fail()) {
            return x; // viskas gerai
        }

        cout << "Klaida! Iveskite skaiciu.\n";
        cin.clear(); // nuima klaidos flag
        cin.ignore(10000, '\n'); // išvalo blogą įvestį
    }
}

double skaitytiDouble(string tekstas) {
    double x;

    while (true) {
        cout << tekstas;
        cin >> x;

        if (!cin.fail()) {
            return x;
        }

        cout << "Klaida! Iveskite skaiciu.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

void rikiuotiPagalID(vector<Filmas>& filmai) {
    sort(filmai.begin(), filmai.end(), [](Filmas a, Filmas b) {
        return a.id < b.id; // didėjimo tvarka
    });
}

void nuskaityti(vector<Filmas>& filmai) {
    ifstream in("filmai.txt");
    string eilute;

    while (getline(in, eilute)) {
        stringstream ss(eilute);
        Filmas f;
        string temp;

        getline(ss, temp, ';'); f.id = stoi(temp);
        getline(ss, f.pavadinimas, ';');
        getline(ss, temp, ';'); f.metai = stoi(temp);
        getline(ss, f.zanras, ';');
        getline(ss, temp, ';'); f.ivertinimas = stod(temp);

        filmai.push_back(f);
    }

    in.close();
}

void issaugoti(vector<Filmas>& filmai) {
    ofstream out("filmai.txt");

    for (auto f : filmai) {
        out << f.id << ";"
            << f.pavadinimas << ";"
            << f.metai << ";"
            << f.zanras << ";"
            << f.ivertinimas << endl;
    }

    out.close();
}

// ================= CRUD =================

void rodytiFilmus(const vector<Filmas>& filmai) {
    cout << "\n--- Filmu sarasas ---\n";
    for (auto f : filmai) {
        cout << f.id << " | " << f.pavadinimas
             << " | " << f.metai
             << " | " << f.zanras
             << " | " << f.ivertinimas << endl;
    }
}

void pridetiFilma(vector<Filmas>& filmai) {
    Filmas f;

    while (true) {
        f.id = skaitytiInt("ID: ");

        bool egzistuoja = false;
        for (auto existing : filmai) {
            if (existing.id == f.id) {
                egzistuoja = true;
                break;
            }
        }

        if (!egzistuoja) break;
        cout << "Toks ID jau yra! Bandyk dar karta.\n";
    }

    cin.ignore();
    cout << "Pavadinimas: ";
    getline(cin, f.pavadinimas);

    f.metai = skaitytiInt("Metai: ");

    cin.ignore();
    cout << "Zanras: ";
    getline(cin, f.zanras);

    f.ivertinimas = skaitytiDouble("Ivertinimas: ");

    filmai.push_back(f);

    rikiuotiPagalID(filmai);

    cout << "Filmas pridetas!\n";
}

void redaguotiFilma(vector<Filmas>& filmai) {
    int id;
    cout << "Iveskite ID: ";
    cin >> id;
    cin.ignore();

    for (auto& f : filmai) {
        if (f.id == id) {
            cout << "Naujas pavadinimas: ";
            getline(cin, f.pavadinimas);
            cout << "Nauji metai: ";
            cin >> f.metai;
            cin.ignore();
            cout << "Naujas zanras: ";
            getline(cin, f.zanras);
            cout << "Naujas ivertinimas: ";
            cin >> f.ivertinimas;

            cout << "Atnaujinta!\n";
            return;
        }
    }
    cout << "Filmas nerastas.\n";
}

void istrintiFilma(vector<Filmas>& filmai) {
    int id;
    cout << "Iveskite ID: ";
    cin >> id;

    for (int i = 0; i < filmai.size(); i++) {
        if (filmai[i].id == id) {
            filmai.erase(filmai.begin() + i);
            cout << "Istrinta!\n";
            return;
        }
    }
    cout << "Filmas nerastas.\n";
}

void ieskotiFilmo(const vector<Filmas>& filmai) {
    string pav;
    cout << "Iveskite pavadinima: ";
    cin.ignore();
    getline(cin, pav);

    for (auto f : filmai) {
        if (f.pavadinimas.find(pav) != string::npos) {
            cout << f.id << " | " << f.pavadinimas << endl;
        }
    }
}

void rikiuotiPagalIvertinima(vector<Filmas>& filmai) {
    sort(filmai.begin(), filmai.end(), [](Filmas a, Filmas b) {
        return a.ivertinimas > b.ivertinimas;
    });

    cout << "Surikiuota pagal ivertinima!\n";
}

int main() {
    vector<Filmas> filmai;
    int pasirinkimas;

    nuskaityti(filmai);

    do {
        cout << "\n--- MENIU ---\n";
        cout << "1. Rodyti filmus\n";
        cout << "2. Prideti filma\n";
        cout << "3. Redaguoti filma\n";
        cout << "4. Istrinti filma\n";
        cout << "5. Ieskoti filmo\n";
        cout << "6. Rikiuoti pagal ivertinima\n";
        cout << "0. Issaugoti ir iseiti\n";
        cout << "Pasirinkimas: ";
        cin >> pasirinkimas;

        switch (pasirinkimas) {
            case 1: rodytiFilmus(filmai); break;
            case 2: pridetiFilma(filmai); break;
            case 3: redaguotiFilma(filmai); break;
            case 4: istrintiFilma(filmai); break;
            case 5: ieskotiFilmo(filmai); break;
            case 6: rikiuotiPagalIvertinima(filmai); break;
            case 0: issaugoti(filmai); cout << "Issaugota!\n"; break;
            default: cout << "Blogas pasirinkimas!\n";
        }

    } while (pasirinkimas != 0);

    return 0;
}
