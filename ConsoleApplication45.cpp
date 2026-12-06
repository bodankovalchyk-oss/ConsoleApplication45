
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
using namespace std;

class Sportovec {
public:
    string name;
    string trener;
    string kraina;

    void vvesty() {
        cin.ignore(10000, '\n');
        cout << "Imya sportsmena: ";
        getline(cin, name);
        cout << "Trener: ";
        getline(cin, trener);
        cout << "Kraina: ";
        getline(cin, kraina);
    }

    void pokazaty(int n) {
        cout << n << ". " << name
            << " | Trener: " << trener
            << " | Kraina: " << kraina << endl;
    }
};

class Zmagannya {
public:
    string name;

    void vvesty() {
        cin.ignore(10000, '\n');
        cout << "Nazva vydu zmahan: ";
        getline(cin, name);
    }

    void pokazaty(int n) {
        cout << n << ". " << name << endl;
    }
};

class Rezultat {
public:
    string sportovec;
    string zmagannya;
    string data;
    int ochky;

    void pokazaty() {
        cout << "Sportsmen: " << sportovec
            << " | Vyd: " << zmagannya
            << " | Data: " << data
            << " | Baly: " << ochky << endl;
    }
};

class Systema {
private:
    vector<Sportovec> sportovci;
    vector<Zmagannya> zmagannya;
    vector<Rezultat> rezultaty;

public:

    void pokazatySport() {
        cout << "\n--- SPORTSMENY ---\n";

        for (int i = 0; i < sportovci.size(); i++)
            sportovci[i].pokazaty(i + 1);

        if (sportovci.empty())
            cout << "Spysok porozhniy!\n";
    }

    void dodatySport() {
        Sportovec s;
        s.vvesty();
        sportovci.push_back(s);
        cout << "Sportsmena dodano!\n";
    }

    void vydalytySport() {
        pokazatySport();

        int n;
        cout << "Nomer sportsmena: ";
        cin >> n;

        if (n >= 1 && n <= sportovci.size()) {
            string name = sportovci[n - 1].name;

            sportovci.erase(sportovci.begin() + n - 1);

            rezultaty.erase(remove_if(rezultaty.begin(), rezultaty.end(),
                [&](Rezultat r) {
                    return r.sportovec == name;
                }), rezultaty.end());

            cout << "Sportsmena vydaleno!\n";
        }
        else cout << "Nepravylniy nomer!\n";
    }

    void redaguvatySport() {
        pokazatySport();

        int n;
        cout << "Nomer sportsmena: ";
        cin >> n;

        if (n >= 1 && n <= sportovci.size()) {
            string oldName = sportovci[n - 1].name;

            sportovci[n - 1].vvesty();

            for (auto& r : rezultaty) {
                if (r.sportovec == oldName)
                    r.sportovec = sportovci[n - 1].name;
            }

            cout << "Dani zmineno!\n";
        }
        else cout << "Nepravylniy nomer!\n";
    }

    void pokazatyZmagannya() {
        cout << "\n--- VYDY ZMAHAN ---\n";

        for (int i = 0; i < zmagannya.size(); i++)
            zmagannya[i].pokazaty(i + 1);

        if (zmagannya.empty())
            cout << "Spysok porozhniy!\n";
    }

    void dodatyZmagannya() {
        Zmagannya z;
        z.vvesty();
        zmagannya.push_back(z);
        cout << "Vyd zmahan dodano!\n";
    }

    void vydalytyZmagannya() {
        pokazatyZmagannya();

        int n;
        cout << "Nomer vydu zmahan: ";
        cin >> n;

        if (n >= 1 && n <= zmagannya.size()) {
            string name = zmagannya[n - 1].name;

            zmagannya.erase(zmagannya.begin() + n - 1);

            rezultaty.erase(remove_if(rezultaty.begin(), rezultaty.end(),
                [&](Rezultat r) {
                    return r.zmagannya == name;
                }), rezultaty.end());

            cout << "Vyd zmahan vydaleno!\n";
        }
        else cout << "Nepravylniy nomer!\n";
    }

    void redaguvatyZmagannya() {
        pokazatyZmagannya();

        int n;
        cout << "Nomer vydu zmahan: ";
        cin >> n;

        if (n >= 1 && n <= zmagannya.size()) {
            string oldName = zmagannya[n - 1].name;

            zmagannya[n - 1].vvesty();

            for (auto& r : rezultaty) {
                if (r.zmagannya == oldName)
                    r.zmagannya = zmagannya[n - 1].name;
            }

            cout << "Vyd zmahan zmineno!\n";
        }
        else cout << "Nepravylniy nomer!\n";
    }

    void dodatyRezultat() {
        if (sportovci.empty() || zmagannya.empty()) {
            cout << "Spochatku dodajte sportsmeniv i vydy zmahan!\n";
            return;
        }

        pokazatySport();

        int s;
        cout << "Vyberit sportsmena: ";
        cin >> s;

        if (s < 1 || s > sportovci.size()) {
            cout << "Nepravylniy nomer!\n";
            return;
        }

        pokazatyZmagannya();

        int z;
        cout << "Vyberit vyd zmahan: ";
        cin >> z;

        if (z < 1 || z > zmagannya.size()) {
            cout << "Nepravylniy nomer!\n";
            return;
        }

        Rezultat r;

        r.sportovec = sportovci[s - 1].name;
        r.zmagannya = zmagannya[z - 1].name;

        cin.ignore(10000, '\n');

        cout << "Data zmahan: ";
        getline(cin, r.data);

        cout << "Kilkist baliv: ";
        cin >> r.ochky;

        rezultaty.push_back(r);

        cout << "Rezultat dodano!\n";
    }

    void pokazatyRezultaty() {
        cout << "\n--- REZULTATY ZMAHAN ---\n";

        for (auto r : rezultaty)
            r.pokazaty();

        if (rezultaty.empty())
            cout << "Rezultativ nemae!\n";
    }

    void peremozec() {
        if (rezultaty.empty()) {
            cout << "Rezultativ nemae!\n";
            return;
        }

        pokazatyZmagannya();

        int n;
        cout << "Vyberit vyd zmahan: ";
        cin >> n;

        if (n < 1 || n > zmagannya.size()) {
            cout << "Nepravylniy nomer!\n";
            return;
        }

        string name = zmagannya[n - 1].name;
        int maxOchky = -1;

        for (auto r : rezultaty) {
            if (r.zmagannya == name && r.ochky > maxOchky)
                maxOchky = r.ochky;
        }

        bool found = false;

        cout << "\n--- PEREMOZCI ---\n";

        for (auto r : rezultaty) {
            if (r.zmagannya == name && r.ochky == maxOchky) {
                cout << "Peremozec: " << r.sportovec
                    << " | Baly: " << r.ochky << endl;
                found = true;
            }
        }

        if (!found)
            cout << "Rezultativ nemae!\n";
    }

    void saveSport() {
        ofstream f("sportovci.txt");

        for (auto s : sportovci)
            f << s.name << endl
            << s.trener << endl
            << s.kraina << endl;

        f.close();
        cout << "Sportsmeniv zberezheno!\n";
    }

    void loadSport() {
        ifstream f("sportovci.txt");

        if (!f) {
            cout << "Fail ne znaideno!\n";
            return;
        }

        sportovci.clear();
        Sportovec s;

        while (getline(f, s.name) &&
            getline(f, s.trener) &&
            getline(f, s.kraina)) {
            sportovci.push_back(s);
        }

        f.close();
        cout << "Sportsmeniv zavantazheno!\n";
    }

    void saveZmagannya() {
        ofstream f("zmagannya.txt");

        for (auto z : zmagannya)
            f << z.name << endl;

        f.close();
        cout << "Vydy zmahan zberezheno!\n";
    }

    void loadZmagannya() {
        ifstream f("zmagannya.txt");

        if (!f) {
            cout << "Fail ne znaideno!\n";
            return;
        }

        zmagannya.clear();
        Zmagannya z;

        while (getline(f, z.name))
            zmagannya.push_back(z);

        f.close();
        cout << "Vydy zmahan zavantazheno!\n";
    }

    void saveRezultaty() {
        ofstream f("rezultaty.txt");

        for (auto r : rezultaty) {
            f << r.sportovec << endl
                << r.zmagannya << endl
                << r.data << endl
                << r.ochky << endl;
        }

        f.close();
        cout << "Rezultaty zberezheno!\n";
    }

    void loadRezultaty() {
        ifstream f("rezultaty.txt");

        if (!f) {
            cout << "Fail ne znaideno!\n";
            return;
        }

        rezultaty.clear();
        Rezultat r;

        while (getline(f, r.sportovec) &&
            getline(f, r.zmagannya) &&
            getline(f, r.data) &&
            (f >> r.ochky)) {
            f.ignore(10000, '\n');
            rezultaty.push_back(r);
        }

        f.close();
        cout << "Rezultaty zavantazheno!\n";
    }

    void menu() {
        int vibor;

        do {
            cout << "\n====================================\n";
            cout << "       ZMAHANNYA Z KIKBOKSYNHU\n";
            cout << "====================================\n";
            cout << "1. Pokazaty sportsmeniv\n";
            cout << "2. Dodaty sportsmena\n";
            cout << "3. Vydalyty sportsmena\n";
            cout << "4. Redaguvaty sportsmena\n";
            cout << "5. Pokazaty vydy zmahan\n";
            cout << "6. Dodaty vyd zmahan\n";
            cout << "7. Vydalyty vyd zmahan\n";
            cout << "8. Redaguvaty vyd zmahan\n";
            cout << "9. Dodaty rezultat zmahan\n";
            cout << "10. Pokazaty rezultaty\n";
            cout << "11. Vyznachyty peremoztsya\n";
            cout << "12. Zberehty sportsmeniv u fail\n";
            cout << "13. Zavantazhyty sportsmeniv z failu\n";
            cout << "14. Zberehty vydy zmahan u fail\n";
            cout << "15. Zavantazhyty vydy zmahan z failu\n";
            cout << "16. Zberehty rezultaty u fail\n";
            cout << "17. Zavantazhyty rezultaty z failu\n";
            cout << "0. Vyhid\n";
            cout << "====================================\n";
            cout << "Vash vybir: ";

            if (!(cin >> vibor)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Vvedit chyslo!\n";
                continue;
            }

            switch (vibor) {
            case 1: pokazatySport(); break;
            case 2: dodatySport(); break;
            case 3: vydalytySport(); break;
            case 4: redaguvatySport(); break;
            case 5: pokazatyZmagannya(); break;
            case 6: dodatyZmagannya(); break;
            case 7: vydalytyZmagannya(); break;
            case 8: redaguvatyZmagannya(); break;
            case 9: dodatyRezultat(); break;
            case 10: pokazatyRezultaty(); break;
            case 11: peremozec(); break;
            case 12: saveSport(); break;
            case 13: loadSport(); break;
            case 14: saveZmagannya(); break;
            case 15: loadZmagannya(); break;
            case 16: saveRezultaty(); break;
            case 17: loadRezultaty(); break;
            case 0: cout << "Programu zaversheno!\n"; break;
            default: cout << "Nepravylniy vybir!\n";
            }

        } while (vibor != 0);
    }
};

int main() {
    Systema systema;
    systema.menu();
    return 0;
}
