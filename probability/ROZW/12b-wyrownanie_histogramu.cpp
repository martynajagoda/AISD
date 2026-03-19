#include <cmath>
#include <iostream>
#include <iomanip>
#include <fstream>

using namespace std;
using uchar = unsigned char;

int main(int liczba_argumentow, char* argumenty[])
{
    if (liczba_argumentow < 2)
    {
        cerr << "Użycie: " << argumenty[0] << " <wejście> <wyjście>\n";
        return 1;
    }

    ifstream wejscie(argumenty[1], ios::in | ios::binary);
    if (!wejscie.is_open())
    {
        cout << "Nie można otworzyć pliku:" << argumenty[1] << "\n";
        return 2;
    }

    ofstream wyjscie(argumenty[2], ios::out | ios::binary);
    if (!wyjscie.is_open())
    {
        cout << "Nie można utworzyć pliku:" << argumenty[2] << "\n";
        return 2;
    }

    string format;
    int wys, szer, jasnosc;
    wejscie >> format >> szer >> wys >> jasnosc;
    wejscie.ignore();
    uchar** obrazek = new uchar*[wys];
    int histogram[256]{};

    for (int w = 0; w < wys; ++w)
    {
        obrazek[w] = new uchar[szer]{};

        for (int k = 0; k < szer; ++k)
        {
            uchar wartosc = wejscie.get();
            obrazek[w][k] = wartosc;
            histogram[wartosc]++;
        }
    }
    for (int i = 0; i <= jasnosc; ++i) {
        //debug << "[" << setw(3) << i << "]" << setw(6) << histogram[i];
    }


    int dystrybuanta[256]{};
    int suma = 0;
    for (int i = 0; i < 256; ++i)
    {
        suma += histogram[i];
        dystrybuanta[i] = suma;
    }
    //debug << "Dystrybuanta" << endl;
    for (int i = 0; i <= jasnosc; ++i) {
        //debug << "[" << setw(3) << i << "]" << setw(6) << dystrybuanta[i];
    }
    //debug << endl;

    // Szukamy minimalnej niezerowa wartość dystrybuanty
    int min_dyst = 0;
    for (int wartosc: dystrybuanta)
    {
        if (wartosc > 0)
        {
            min_dyst = wartosc;
            break;
        }
    }

    // budowa tablicy nowych odcieni, taka mapa stary odcień -> nowy odcień
    int liczba_pikseli = szer * wys;
    uchar nowe_wartosci[256]{};
    for (int i = 0; i < 256; ++i)
    {
        nowe_wartosci[i] = static_cast<uchar>(round(
                255.f * (dystrybuanta[i] - min_dyst) / (liczba_pikseli - min_dyst)));
    }

    //debug << "Nowe wartości" << endl;
    for (int i = 0; i <= jasnosc; ++i) {
        //debug << "[" << setw(3) << i << "]" << setw(6) << (int)nowe_wartosci[i];
    }
    //debug << endl;

    // Dopasowanie histogramu
    for (int w = 0; w < wys; ++w) {
        for (int k = 0; k < szer; ++k) {
            obrazek[w][k] = nowe_wartosci[obrazek[w][k]];
        }
    }

    wyjscie << "P5\n" << szer << " " << wys << "\n" << "255\n";
    for (int w = 0; w < wys; ++w)
    {
        for (int k = 0; k < szer; ++k)
        {
            wyjscie.put(obrazek[w][k]);
        }
    }
    wyjscie.close();

    for (int w = 0; w < wys; ++w)
    {
        delete [] obrazek[w];
    }
    delete [] obrazek;

    return 0;
}
