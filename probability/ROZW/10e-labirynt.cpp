 #define DEBUG
 #define RYSOWANIE


#include <fstream>
#include <iostream>

#ifdef RYSOWANIE
#include <SFML/Graphics.hpp>
using namespace sf;
#endif

using namespace std;

#ifdef DEBUG
ostream& debug = cout;
#else
    ostream debug = ostream(nullptr);
#endif

typedef unsigned char uchar;

enum POLE
{
    SCIEZKA = 255,
    ZLA_SCIEZKA = 200,
    SCIANA = 0,
    ODWIEDZONE = 128
};

uchar** tab = nullptr;
int wysokosc = 0;
int szerokosc = 0;
int opoznienie = 0;
int wejscie_k, wejscie_w;
int wyjscie_k, wyjscie_w;

#ifdef RYSOWANIE

struct Wyjdz : exception
{
};

class Szkicownik
{
    int blok = 0;
    int wysokosc;
    int szerokosc;
    uchar** tab;
    RenderWindow* win;
    RectangleShape pole_sciany;
    RectangleShape pole_odwiedzone;
    RectangleShape pole_zla_sciezka;
    Event zdarzenie{};

public:
    Szkicownik(uchar** tab, int szerokosc, int wysokosc) : tab(tab), wysokosc(wysokosc), szerokosc(szerokosc)
    {
        int szerokosc_bloku = (VideoMode::getDesktopMode().height - 50) / wysokosc;
        int wysokosc_bloku = (VideoMode::getDesktopMode().width - 50) / szerokosc;
        blok = min(szerokosc_bloku, wysokosc_bloku);
        win = new RenderWindow(VideoMode(szerokosc * blok, wysokosc * blok), "Szkicownik");

        pole_sciany.setSize(Vector2f(blok, blok));
        pole_sciany.setFillColor(Color::Black);
        pole_odwiedzone.setSize(Vector2f(blok, blok));
        pole_odwiedzone.setFillColor(Color::Red);
        pole_zla_sciezka.setSize(Vector2f(blok, blok));
        pole_zla_sciezka.setFillColor(Color::Yellow);
    }

    void rysuj()
    {
        rysuj_plansze();
        czekaj();
    }

    void rysuj_plansze()
    {
        win->clear(Color::White);

        for (int w = 0; w < wysokosc; w++)
        {
            for (int k = 0; k < szerokosc; k++)
            {
                switch (tab[w][k])
                {
                case SCIANA:
                    pole_sciany.setPosition(k * blok, w * blok);
                    win->draw(pole_sciany);
                    break;
                case ODWIEDZONE:
                    pole_odwiedzone.setPosition(k * blok, w * blok);
                    win->draw(pole_odwiedzone);
                    break;
                case ZLA_SCIEZKA:
                    pole_zla_sciezka.setPosition(k * blok, w * blok);
                    win->draw(pole_zla_sciezka);
                    break;
                }
            }
        }
        win->display();
    }

    void czekaj()
    {
        Clock clock;
        Time updateInterval = milliseconds(opoznienie);

        // if (opoznienie > 0)
        // {
        // sleep(milliseconds(opoznienie));
        // }
        while (win->pollEvent(zdarzenie) || clock.getElapsedTime() < updateInterval)
        {
            if (zdarzenie.type == Event::Closed ||
                zdarzenie.type == Event::KeyPressed && zdarzenie.key.code == sf::Keyboard::Escape)
                throw Wyjdz();
        }
    }

    void gratulacje()
    {
        unsigned int rgbColour[3];

        rgbColour[0] = 255;
        rgbColour[1] = 0;
        rgbColour[2] = 0;

        for (int decColour = 0; decColour < 3; decColour += 1)
        {
            int incColour = (decColour + 1) % 3;

            for (int i = 0; i < 255; i += 1)
            {
                rgbColour[decColour] -= 1;
                rgbColour[incColour] += 1;

                pole_sciany.setFillColor(Color(rgbColour[0], rgbColour[1], rgbColour[2]));
                rysuj_plansze();
                sleep(milliseconds(2));
            }
        }
        pole_sciany.setFillColor(Color::Black);
    }

    ~Szkicownik()
    {
        win->close();
    }
};

Szkicownik* szkicownik = nullptr;
#endif

void wypisz_ascii();

void wczytaj_obrazek(const char* sciezka);

void zapisz_obrazek(const char * plik_wyjsciowy);

void znajdz_pole_ramki(int& start_w, int& start_k, int wiersz_ramki, int kolumna_ramki);

int smigaj(int w, int k);

int main(int liczba_argumentow, char* tablica_argumentow[])
{
    if (liczba_argumentow < 3)
    {
        cout << "Użycie: <plik_wejściowy> <plik_wyjściowy> [opóźnienie rysowania]";
        return 1;
    }
    if (liczba_argumentow == 4)
    {
        opoznienie = atoi(tablica_argumentow[3]);
    }
    wczytaj_obrazek(tablica_argumentow[1]);

    znajdz_pole_ramki(wejscie_w, wejscie_k, 0, 0);
    debug << "Wejście: [" << wejscie_w << ", " << wejscie_k << "]\n";
    znajdz_pole_ramki(wyjscie_w, wyjscie_k, wysokosc - 1, szerokosc - 1);
    debug << "Wyjście: [" << wyjscie_w << ", " << wyjscie_k << "]\n";

#ifdef RYSOWANIE
    szkicownik = new Szkicownik(tab, szerokosc, wysokosc);
    szkicownik->rysuj();
    try
    {
        smigaj(wejscie_k, wejscie_w);
    }
    catch(Wyjdz&)
    {
        return 1;
    }
#else
    smigaj(wejscie_w, wejscie_k);
#endif

    zapisz_obrazek(tablica_argumentow[2]);
    wypisz_ascii();
    return 0;
}

int smigaj(int w, int k)
{
    tab[w][k] = ODWIEDZONE;
#ifdef RYSOWANIE
    szkicownik->rysuj();
#endif
    // jeśli znaleziono wyjście - warunek końca
    if (w == wyjscie_w && k == wyjscie_k)
    {
#ifdef RYSOWANIE
        szkicownik->gratulacje();
#endif
        return 1;
    }
    // sprawdzamy górne
    if (w > 0 && tab[w - 1][k] == SCIEZKA)
    {
        if (smigaj(w - 1, k)) return 1;
    }
    // sprawdzamy prawo
    if (k < szerokosc - 1 && tab[w][k + 1] == SCIEZKA)
    {
        if (smigaj(w, k + 1)) return 1;
    }
    // sprawdzamy dolne
    if (w < wysokosc - 1 && tab[w + 1][k] == SCIEZKA)
    {
        if (smigaj(w + 1, k)) return 1;
    }
    // sprawdzamy lewo
    if (k > 0 && tab[w][k - 1] == SCIEZKA)
    {
        if (smigaj(w, k - 1)) return 1;
    }
    // wracamy
    tab[w][k] = ZLA_SCIEZKA;
#ifdef RYSOWANIE
    szkicownik->rysuj();
#endif

    return 0;
}

void wypisz_ascii()
{
    for (int w = 0; w < wysokosc; ++w)
    {
        for (int k = 0; k < szerokosc; ++k)
        {
            switch (tab[w][k])
            {
            case SCIANA:
                cout << "#";
                break;
            case SCIEZKA:
                cout << " ";
                break;
            case ZLA_SCIEZKA:
                cout << "x";
                break;
            case ODWIEDZONE:
                cout << "*";
                break;
            }
        }
        cout << "\n";
    }
}

void wczytaj_obrazek(const char* sciezka)
{
    ifstream plik;
    plik.open(sciezka, ios::in | ios::binary);
    if (!plik)
    {
        cerr << "Bład otwarcia pliku\n";
        exit(1);
    }

    string format;
    int jasnosc;
    plik >> format >> szerokosc >> wysokosc >> jasnosc;
    plik.ignore(); // pomijanie nowej lini
    debug << "Format: " << format << endl;;
    debug << "Szerokość: " << szerokosc << ", Wysokość: " << wysokosc << endl;;
    debug << "Jasnosc: " << jasnosc << endl;

    tab = new uchar*[wysokosc];
    for (int w = 0; w < wysokosc; ++w)
    {
        tab[w] = new uchar[szerokosc];
    }
    for (int w = 0; w < wysokosc; ++w)
    {
        for (int k = 0; k < szerokosc; ++k)
        {
            tab[w][k] = plik.get();
        }
    }
    plik.close();
}

void zapisz_obrazek(const char * plik_wyjsciowy)
{
    ofstream plik;
    plik.open(plik_wyjsciowy, ios::out | ios::binary);

    if (!plik)
    {
        cerr << "Bład otwarcia pliku\n";
        exit(1);
    }
    plik << "P5\n" << szerokosc << " " << wysokosc << "\n255\n";

    for (int w = 0; w < wysokosc; ++w)
    {
        for (int k = 0; k < szerokosc; ++k)
        {
            plik.put(tab[w][k]);
        }
    }
    plik.close();
}

void znajdz_pole_ramki(int& start_w, int& start_k, int wiersz_ramki, int kolumna_ramki)
{
    start_k = -1, start_w = -1;
    for (int k = 0; k < szerokosc; ++k)
    {
        if (tab[wiersz_ramki][k] == SCIEZKA)
        {
            start_k = k;
            start_w = wiersz_ramki;
            return;
        }
    }
    for (int w = 0; w < wysokosc; ++w)
    {
        if (tab[w][kolumna_ramki] == SCIEZKA)
        {
            start_k = kolumna_ramki;
            start_w = w;
            return;
        }
    }
    cerr << "Nie znaleziono pola startowego\n";
}
