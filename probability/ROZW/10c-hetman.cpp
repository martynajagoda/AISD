 #define DEBUG
// #define RYSOWANIE

#include <iostream>
using namespace std;

#ifdef RYSOWANIE
#include <SFML/Graphics.hpp>
using namespace sf;
#endif


constexpr int PUSTE = -1;

#ifdef DEBUG
ostream& debug = cout;
#else
ostream debug = ostream(nullptr);
#endif


string tab(int liczba)
{
    return string(liczba * 2, ' ');
}
#ifdef RYSOWANIE

class Szkicownik {
    int n;
    int * pozycje;
    const int blok = 100;
    RenderWindow *win;
    RectangleShape czarne_pole;
    Texture tekstura;
    Sprite hetman;
    Event zdarzenie{};
public:
    Szkicownik(int * pozycje, int n) : pozycje{pozycje}, n{n}
    {
        win = new RenderWindow(VideoMode(n * blok, n * blok), "Szkicownik");

        czarne_pole.setSize(Vector2f(blok, blok));
        czarne_pole.setFillColor(Color::Black);
        tekstura.loadFromFile("hetman.png");
        hetman.setTexture(tekstura);
        hetman.setScale(blok / 480.0f, blok / 480.f);
    }

    void rysuj()
    {
        win->clear(Color::White);
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if ((i + j) % 2)
                {
                    czarne_pole.setPosition(j * blok, i * blok);
                    win->draw(czarne_pole);
                }
                if (pozycje[j] == i)
                {
                    hetman.setPosition(j * blok, i * blok);
                    win->draw(hetman);
                }
            }
        }

        while (win->isOpen())
        {
            while (win->pollEvent(zdarzenie))
            {
                if (zdarzenie.type == Event::Closed || zdarzenie.type == Event::KeyPressed && zdarzenie.key.code == sf::Keyboard::Escape)
                    return;
            }
            win->display();
            sleep(milliseconds(100));
        }
    }

    ~Szkicownik()
    {
        win->close();
    }
};

Szkicownik *szachownica = nullptr;
#endif


void wypisz(int* pozycje, int n)
{
    static int licznik = 0; // nr rozwiązania
    debug << "=========================" << endl <<
        "Ustawienie nr " << ++licznik << endl <<
        "-------------------------" << endl;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (pozycje[j] == i)
                cout << "[]";
            else
            {
                if ((i + j) % 2)
                    cout << "##";
                else
                    cout << "  ";
            }
        }
        cout << endl;
    }
    cout << endl;
}

void szukaj(int* pozycje, int n, int wiersz)
{
    debug << endl;
    debug << tab(wiersz) << "Szukam miejsca dla hetmana: " << wiersz << endl;
    if (wiersz >= n) // jeśli dojdziemy do N to znaczy że już jest cała tablica wypełniona i mozna ją wypisać
    {
        wypisz(pozycje, n);
#ifdef RYSOWANIE
        szachownica->rysuj();
#endif

        return;
    }
    for (int kolumna = 0; kolumna < n; kolumna++) // pętla do szukania wolnego pola dla wiersza 'wiersz'
        if (pozycje[kolumna] == PUSTE) // jeśli pole jest wolne / czy nie jest atakowane poziomo/pionowo
        {
            debug << tab(wiersz) << "Kolumna " << kolumna << " jest wolna" << endl;
            bool czy_atakowane = false;
            for (int i = 0; i < n; i++)
            {
                // jeśli jest inny hetman kolumna atakuje
                if (pozycje[i] != PUSTE && (abs(kolumna - i) == wiersz - pozycje[i]))
                {
                    debug << tab(wiersz) << "Hetman " << pozycje[i] << " z kolumny " << i << " atakuje bo abs("
                        << kolumna << " - " << i
                        << ") == " << wiersz << " - " << pozycje[i] << endl;
                    czy_atakowane = true; // pole jest atakowane, więc można przerwać
                    break;
                }
            }
            if (!czy_atakowane) // jeśli pole nie jest atakowane
            {
                debug << tab(wiersz) << "Ustawiam hetmana " << wiersz << " na " << kolumna << endl;
                pozycje[kolumna] = wiersz; // ustawiamy na nim hetmana
#ifdef RYSOWANIE
                szachownica->rysuj();
#endif
                szukaj(pozycje, n, wiersz + 1); // przechodzimy do następnego wiersza
                debug << tab(wiersz) << "Ściągam hetmana " << pozycje[kolumna] << " z " << kolumna << endl;
                pozycje[kolumna] = PUSTE; // usuwamy hetmana kolumna szukamy kolejnego pola
#ifdef RYSOWANIE
                szachownica->rysuj();
#endif
            }
        }
        else
        {
            debug << tab(wiersz) << "Kolumna " << kolumna << " jest zajęta" << endl;
        }
}


int main()
{
    int n = 4;
    cout << "N: ";
    cin >> n;
    int* pozycje = new int[n];
#ifdef RYSOWANIE
    szachownica = new Szkicownik(pozycje, n);
#endif

    for (int i = 0; i < n; i++)
        pozycje[i] = PUSTE;

    szukaj(pozycje, n, 0); // startujemy od wiersza 0

#ifdef RYSOWANIE
    delete szachownica;
#endif
    delete [] pozycje;

    return 0;
}
