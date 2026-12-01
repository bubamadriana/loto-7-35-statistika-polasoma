
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>
#include <random>

using namespace std;

const int MAX_IZVLACENJA = 1000;
const int MAX_TROJKI = 7000;
const int MAX_KOMBINACIJA = 1000;

struct Izvlacenje {
    string datum;
    int kolo;
    int brojevi[7];
    int dodatni;
};

struct Trojka {
    int prvi;
    int drugi;
    int treci;
    int pojavljivanja;
};

bool ucitajRezultate(Izvlacenje izvuceni[], int &brojIzvlacenja) {
    ifstream datoteka("rezultati.csv");

    if (!datoteka.is_open()) {
        cout << "Greska: nije moguce otvoriti rezultati.csv!\n";
        return false;
    }

    string redak;
    getline(datoteka, redak);
    brojIzvlacenja = 0;

    while (getline(datoteka, redak)) {
        if (redak.empty()) continue;

        if (brojIzvlacenja >= MAX_IZVLACENJA) {
            cout << "Dosegnut je maksimalan broj izvlacenja.\n";
            break;
        }

        string polja[10];
        stringstream ss(redak);
        bool ispravno = true;

        for (int i = 0; i < 10; i++) {
            if (!getline(ss, polja[i], ';')) {
                ispravno = false;
                break;
            }
        }

        if (!ispravno) {
            cout << "Preskocen neispravan redak: " << redak << "\n";
            continue;
        }

        try {
            Izvlacenje novo;
            novo.datum = polja[0];
            novo.kolo = stoi(polja[1]);

            bool zauzet[36] = {false};

            for (int i = 0; i < 7; i++) {
                novo.brojevi[i] = stoi(polja[i + 2]);

                if (novo.brojevi[i] < 1 ||
                    novo.brojevi[i] > 35 ||
                    zauzet[novo.brojevi[i]]) {
                    ispravno = false;
                } else {
                    zauzet[novo.brojevi[i]] = true;
                }
            }

            novo.dodatni = stoi(polja[9]);

            if (novo.datum.empty() ||
                novo.dodatni < 1 ||
                novo.dodatni > 35) {
                ispravno = false;
            }

            if (!ispravno) {
                cout << "Preskocen neispravan redak: " << redak << "\n";
                continue;
            }

            sort(novo.brojevi, novo.brojevi + 7);

            izvuceni[brojIzvlacenja] = novo;
            brojIzvlacenja++;
        }
        catch (...) {
            cout << "Preskocen neispravan redak: " << redak << "\n";
        }
    }

    datoteka.close();
    return true;
}

void brojiTrojke(int brojevi[], Trojka trojke[], int &brojTrojki) {
    for (int i = 0; i < 7; i++) {
        for (int j = i + 1; j < 7; j++) {
            for (int k = j + 1; k < 7; k++) {
                int pozicija = -1;

                for (int t = 0; t < brojTrojki; t++) {
                    if (trojke[t].prvi == brojevi[i] &&
                        trojke[t].drugi == brojevi[j] &&
                        trojke[t].treci == brojevi[k]) {
                        pozicija = t;
                        break;
                    }
                }

                if (pozicija == -1) {
                    trojke[brojTrojki].prvi = brojevi[i];
                    trojke[brojTrojki].drugi = brojevi[j];
                    trojke[brojTrojki].treci = brojevi[k];
                    trojke[brojTrojki].pojavljivanja = 1;
                    brojTrojki++;
                } else {
                    trojke[pozicija].pojavljivanja++;
                }
            }
        }
    }
}

void ispisiUcestalost(int frekvencija[]) {
    cout << "\nUCESTALOST SVIH BROJEVA\n";

    for (int i = 1; i <= 35; i++) {
        cout << i << ": " << frekvencija[i] << " puta\n";
    }
}

void ispisiNajcesce(int frekvencija[], bool najcesci) {
    int kopija[36];

    for (int i = 1; i <= 35; i++) {
        kopija[i] = frekvencija[i];
    }

    if (najcesci) {
        cout << "\nTOP 5 NAJČEŠĆIH BROJEVA\n";
    } else {
        cout << "\nTOP 5 NAJRJEĐIH BROJEVA\n";
    }

    for (int i = 0; i < 5; i++) {
        int izabrani = -1;

        for (int j = 1; j <= 35; j++) {
            if (izabrani == -1 ||
                (najcesci && kopija[j] > kopija[izabrani]) ||
                (!najcesci && kopija[j] < kopija[izabrani])) {
                izabrani = j;
            }
        }

        cout << izabrani << " - " << kopija[izabrani] << " puta\n";

        if (najcesci) {
            kopija[izabrani] = -1;
        } else {
            kopija[izabrani] = 100000;
        }
    }
}

void ispisiNajcesceParove(int parovi[36][36]) {
    int kopija[36][36];

    for (int i = 1; i <= 35; i++) {
        for (int j = 1; j <= 35; j++) {
            kopija[i][j] = parovi[i][j];
        }
    }

    cout << "\nTOP 5 NAJČEŠĆIH PAROVA\n";

    for (int n = 0; n < 5; n++) {
        int prvi = -1;
        int drugi = -1;
        int najveci = 0;

        for (int i = 1; i <= 35; i++) {
            for (int j = i + 1; j <= 35; j++) {
                if (kopija[i][j] > najveci) {
                    najveci = kopija[i][j];
                    prvi = i;
                    drugi = j;
                }
            }
        }

        if (prvi == -1) break;

        cout << prvi << " i " << drugi << " - "
             << najveci << " puta\n";

        kopija[prvi][drugi] = 0;
    }
}

void ispisiNajcesceTrojke(Trojka trojke[], int brojTrojki) {
    int kopija[MAX_TROJKI];

    for (int i = 0; i < brojTrojki; i++) {
        kopija[i] = trojke[i].pojavljivanja;
    }

    cout << "\nTOP 5 NAJČEŠĆIH TROJKI\n";

    for (int n = 0; n < 5; n++) {
        int pozicija = -1;

        for (int i = 0; i < brojTrojki; i++) {
            if (pozicija == -1 || kopija[i] > kopija[pozicija]) {
                pozicija = i;
            }
        }

        if (pozicija == -1 || kopija[pozicija] == 0) break;

        cout << trojke[pozicija].prvi << ", "
             << trojke[pozicija].drugi << ", "
             << trojke[pozicija].treci << " - "
             << kopija[pozicija] << " puta\n";

        kopija[pozicija] = 0;
    }
}

int provjeriKombinaciju(int kombinacija[],
                        Izvlacenje izvuceni[],
                        int brojIzvlacenja) {
    int najvise = 0;

    for (int i = 0; i < brojIzvlacenja; i++) {
        int pogodci = 0;

        for (int j = 0; j < 7; j++) {
            for (int k = 0; k < 7; k++) {
                if (kombinacija[j] == izvuceni[i].brojevi[k]) {
                    pogodci++;
                    break;
                }
            }
        }

        if (pogodci > najvise) {
            najvise = pogodci;
        }
    }

    return najvise;
}

void generirajKombinacije(int brojKombinacija,
                          Izvlacenje izvuceni[],
                          int brojIzvlacenja,
                          int kombinacije[][7],
                          int podudaranja[]) {
    random_device uredaj;
    mt19937 generator(uredaj());
    uniform_int_distribution<int> raspodjela(1, 35);

    for (int i = 0; i < brojKombinacija; i++) {
        bool zauzet[36] = {false};
        int broj = 0;

        while (broj < 7) {
            int novi = raspodjela(generator);

            if (!zauzet[novi]) {
                kombinacije[i][broj] = novi;
                zauzet[novi] = true;
                broj++;
            }
        }

        sort(kombinacije[i], kombinacije[i] + 7);

        podudaranja[i] = provjeriKombinaciju(
            kombinacije[i], izvuceni, brojIzvlacenja
        );
    }
}

void ispisiKombinacije(int brojKombinacija,
                       int kombinacije[][7],
                       int podudaranja[]) {
    cout << "\nGENERIRANE KOMBINACIJE\n";

    for (int i = 0; i < brojKombinacija; i++) {
        cout << i + 1 << ". ";

        for (int j = 0; j < 7; j++) {
            cout << kombinacije[i][j] << " ";
        }

        cout << "| Najvise povijesnih pogodaka: "
             << podudaranja[i] << "\n";
    }
}

void spremiJSON(Izvlacenje izvuceni[],
                int brojIzvlacenja,
                int frekvencija[],
                int parovi[36][36],
                Trojka trojke[],
                int brojTrojki,
                int brojKombinacija,
                int kombinacije[][7],
                int podudaranja[]) {
    ofstream datoteka("podaci.json");

    if (!datoteka.is_open()) {
        cout << "\nGreska pri spremanju podaci.json!\n";
        return;
    }

    datoteka << "{\n";
    datoteka << "\"brojIzvlacenja\":" << brojIzvlacenja << ",\n";
    datoteka << "\"izvlacenja\":[";

    for (int i = 0; i < brojIzvlacenja; i++) {
        if (i > 0) datoteka << ",";

        datoteka << "{\"datum\":\"" << izvuceni[i].datum
                 << "\",\"kolo\":" << izvuceni[i].kolo
                 << ",\"brojevi\":[";

        for (int j = 0; j < 7; j++) {
            if (j > 0) datoteka << ",";
            datoteka << izvuceni[i].brojevi[j];
        }

        datoteka << "],\"dodatni\":" << izvuceni[i].dodatni << "}";
    }

    datoteka << "],\n\"ucestalost\":[";

    for (int i = 1; i <= 35; i++) {
        if (i > 1) datoteka << ",";

        datoteka << "{\"broj\":" << i
                 << ",\"pojavljivanja\":" << frekvencija[i] << "}";
    }

    datoteka << "],\n\"parovi\":[";
    bool prviPar = true;

    for (int i = 1; i <= 35; i++) {
        for (int j = i + 1; j <= 35; j++) {
            if (parovi[i][j] > 0) {
                if (!prviPar) datoteka << ",";

                datoteka << "{\"prvi\":" << i
                         << ",\"drugi\":" << j
                         << ",\"pojavljivanja\":" << parovi[i][j] << "}";

                prviPar = false;
            }
        }
    }

    datoteka << "],\n\"trojke\":[";

    for (int i = 0; i < brojTrojki; i++) {
        if (i > 0) datoteka << ",";

        datoteka << "{\"prvi\":" << trojke[i].prvi
                 << ",\"drugi\":" << trojke[i].drugi
                 << ",\"treci\":" << trojke[i].treci
                 << ",\"pojavljivanja\":" << trojke[i].pojavljivanja << "}";
    }

    datoteka << "],\n\"kombinacije\":[";

    for (int i = 0; i < brojKombinacija; i++) {
        if (i > 0) datoteka << ",";

        datoteka << "{\"brojevi\":[";

        for (int j = 0; j < 7; j++) {
            if (j > 0) datoteka << ",";
            datoteka << kombinacije[i][j];
        }

        datoteka << "],\"najvisePogodaka\":" << podudaranja[i] << "}";
    }

    datoteka << "]\n}\n";
    datoteka.close();

    cout << "\nPodaci su spremljeni u podaci.json.\n";
}

int main() {
    Izvlacenje izvuceni[MAX_IZVLACENJA];
    int frekvencija[36] = {0};
    int parovi[36][36] = {0};
    Trojka trojke[MAX_TROJKI];

    int brojTrojki = 0;
    int brojIzvlacenja = 0;

    cout << "LOTO 7 - STATISTIKA\n";

    if (!ucitajRezultate(izvuceni, brojIzvlacenja)) {
        return 1;
    }

    if (brojIzvlacenja == 0) {
        cout << "Nema podataka za analizu.\n";
        return 1;
    }

    cout << "Ucitano izvlacenja: " << brojIzvlacenja << "\n";

    for (int i = 0; i < brojIzvlacenja; i++) {
        for (int j = 0; j < 7; j++) {
            frekvencija[izvuceni[i].brojevi[j]]++;
        }

        for (int j = 0; j < 7; j++) {
            for (int k = j + 1; k < 7; k++) {
                parovi[izvuceni[i].brojevi[j]][izvuceni[i].brojevi[k]]++;
            }
        }

        brojiTrojke(izvuceni[i].brojevi, trojke, brojTrojki);
    }

    ispisiUcestalost(frekvencija);
    ispisiNajcesce(frekvencija, true);
    ispisiNajcesce(frekvencija, false);
    ispisiNajcesceParove(parovi);
    ispisiNajcesceTrojke(trojke, brojTrojki);

    int brojKombinacija;

    cout << "\nKoliko kombinacija zelite generirati (1-1000)? ";
    cin >> brojKombinacija;

    if (cin.fail() ||
        brojKombinacija < 1 ||
        brojKombinacija > MAX_KOMBINACIJA) {
        cout << "Unesite broj od 1 do 1000.\n";
        return 1;
    }

    int kombinacije[MAX_KOMBINACIJA][7];
    int podudaranja[MAX_KOMBINACIJA];

    generirajKombinacije(
        brojKombinacija,
        izvuceni,
        brojIzvlacenja,
        kombinacije,
        podudaranja
    );

    ispisiKombinacije(brojKombinacija, kombinacije, podudaranja);

    spremiJSON(
        izvuceni,
        brojIzvlacenja,
        frekvencija,
        parovi,
        trojke,
        brojTrojki,
        brojKombinacija,
        kombinacije,
        podudaranja
    );

    return 0;
}
