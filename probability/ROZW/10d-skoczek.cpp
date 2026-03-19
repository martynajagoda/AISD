#define DEBUG

#include <iomanip>
#include <iostream>

using namespace std;

#ifdef DEBUG
ostream& debug = cout;
#else
    ostream debug = ostream(nullptr);
#endif

int ruch_po_wierszu[] = {2, 1, -1, -2, -2, -1, 1, 2};
int ruch_po_kolumnie[] = {1, 2, 2, 1, -1, -2, -2, -1};

int N = 0;
int** tab;

int ile_ruchow = 0;

void wypisz()
{
    for (int w = 0; w < N; ++w)
    {
        for (int k = 0; k < N; ++k)
        {
            cout << setw(4) << tab[w][k];
        }
        cout << endl;
    }
}

int czy_puste_pole(int w, int k)
{
    return w < N && w >= 0 && k < N && k >= 0 && tab[w][k] == 0;
}

bool smigaj(int w, int k, int ruch)
{

    debug << "Szukam ruchu " << ruch << " idąc z pola w: "<< w<< ", k: " << k << endl;
#ifdef DEBUG
    wypisz();
#endif

    for (int i = 0; i < 8; ++i)
    {
        if (ruch > N * N)
            return true;
        int nowy_w = w + ruch_po_wierszu[i];
        int nowy_k = k + ruch_po_kolumnie[i];
        if (czy_puste_pole(nowy_w, nowy_k))
        {
            debug << "ustawiam ruch " << ruch << " skoczka na pozycji [" << nowy_w << ", " << nowy_k << "]" << endl;
            tab[nowy_w][nowy_k] = ruch;
            ile_ruchow++;
            if (smigaj(nowy_w, nowy_k, ruch + 1))
                return true;
            debug << "cofam ruch " << ruch << " z pozycji [" << nowy_w << ", " << nowy_k << "]" << endl;
            tab[nowy_w][nowy_k] = 0;
        }
    }
    return false;
}


int main(int argc, char** argv)
{
    if (argc < 4)
    {
        cout << "Użycie: <rozmiar> <startowy_wiersz> <startowa_kolumna>";
        return 1;
    }

    N = atoi(argv[1]);
    int wiersz = atoi(argv[2]);
    int kolumna = atoi(argv[3]);
    tab = new int*[N];
    for (int w = 0; w < N; ++w)
    {
        tab[w] = new int[N];
        for (int k = 0; k < N; ++k)
        {
            tab[w][k] = 0;
        }
    }

    tab[wiersz][kolumna] = 1;
    smigaj(wiersz, kolumna, 2);
    wypisz();
    cout << "Ruchy: " << ile_ruchow << endl;

    return 0;
}
