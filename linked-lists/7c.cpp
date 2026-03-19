#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

const int ROK = 2025;
const int MIESIAC = 11;
const int DZIEN = 28;

struct Pole{
    string data;
    int wiek;
    string imie;
    string nazwisko;
    string godzina;
    string pesel;
    string kolor;
};

template <typename T>
void moje_swap(T &a, T &b){
    T temp = a;
    a = b;
    b= temp;
}

int liczenie_wieku(const string& pesel){
    int rr = stoi(pesel.substr(0,2));
    int mm = stoi(pesel.substr(2,2));
    int dd = stoi(pesel.substr(4,2));
    int rok = 0;
    int miesiac = 0;
    int dzien = dd;
    if (mm >= 1 && mm <= 12){
        rok = 1900 + rr;
        miesiac = mm;
    }
    else if (mm >= 21 && mm <= 32){
        rok = 2000 + rr;
        miesiac = mm-20;
    }
    int wiek = ROK - rok;
    if (MIESIAC < miesiac || MIESIAC == miesiac && DZIEN <dzien){
        wiek--;
    }
    return wiek;
}

void sortowanie_nazwiska(Pole* tab, int n, bool rosnaco){
    for (int i = 0; i < n -1; i++){
        for (int j =0; j < n-1 -i; j++){
            if ((rosnaco && tab[j].nazwisko > tab[j+1].nazwisko) ||
                (!rosnaco && tab[j].nazwisko < tab[j+1].nazwisko)){
                moje_swap(tab[j],tab[j+1]);
            }
            else if (tab[j].nazwisko == tab[j+1].nazwisko){
                    if ((rosnaco && tab[j].imie > tab[j+1].imie) ||
                    (!rosnaco && tab[j].imie < tab[j+1].imie)){
                        moje_swap(tab[j],tab[j+1]);
                }
            }
        }
    }
}

int porownaj_daty(const string& data1,const string& godzina1, const string& data2,const string& godzina2){
    string d1 = data1 +godzina1;
    string d2 = data2 +godzina2;
    if (d1 < d2) return -1;
    if (d1 > d2) return 1;
    return 0;
}

void sortowanie_data(Pole* tab, int n, bool rosnaco){
      for (int i = 0; i < n -1; i++){
            for (int j =0; j < n-1-i; j++){
                  int porownanie = porownaj_daty(tab[j].data, tab[j].godzina, tab[j+1].data, tab[j+1].godzina);
                  if ((rosnaco && porownanie > 0) || (!rosnaco && porownanie < 0)){
                    moje_swap(tab[j], tab[j+1]);
                  }
            }
      }
}

void sortowanie_wiek(Pole* tab, int n, bool rosnaco){
      for (int i = 0; i < n -1; i++){
            for (int j =0; j < n-1-i; j++){
                  if ((rosnaco && liczenie_wieku(tab[j].pesel) >liczenie_wieku(tab[j+1].pesel)) || (!rosnaco && liczenie_wieku(tab[j].pesel) <liczenie_wieku(tab[j+1].pesel))){
                    moje_swap(tab[j], tab[j+1]);
                  }
            }
      }
}

int main(int argc, char* argv[]){
    if (argc != 4){
        cerr << "Niedopowiednia liczba argumentów\n";
        return 1;
    }
    ifstream plik0(argv[1]);
    string pole = argv[2];
    string porzadek = argv[3];
    if (!plik0){
        cerr << "Nieudało się otworzyć pliku\n";
        return 1;
    }
    string linia_temp;
    int n =0;
    while (getline(plik0, linia_temp)){
        n++;
    }
    plik0.close();
    ifstream plik(argv[1]);
    Pole* tab = new Pole[n];
    for (int i = 0; i < n; i++){
        string linia;
        getline(plik, linia);
        cout << linia << endl;
        stringstream ss(linia);
        ss >> tab[i].data >> tab[i].godzina>>tab[i].pesel>>tab[i].kolor >> tab[i].imie >> tab[i].nazwisko;
        tab[i].wiek = liczenie_wieku(tab[i].pesel);
    }
    bool rosnaco = true;
    if (porzadek=="malejaco") rosnaco=false;
    if (pole=="data"){
        sortowanie_data(tab, n, rosnaco);
    }
    else if (pole=="wiek"){
        sortowanie_wiek(tab, n, rosnaco);
    }
    else if (pole=="nazwisko"){
        sortowanie_nazwiska(tab, n, rosnaco);
    }
    else{
        cout << "Niepoprawne dane wejściowe\n";
        return 1;
    }
    cout << endl;
    for (int i = 0; i < n; i++){
        cout << tab[i].data << " ";
        cout << tab[i].godzina << " ";
        cout << tab[i].pesel<< " ";
        cout << tab[i].kolor<< " ";
        cout << tab[i].imie<< " ";
        cout << tab[i].nazwisko << " ";
        cout << tab[i].wiek;
        cout << endl;
    }
    return 0;
}