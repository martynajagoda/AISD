#include <iostream>
#include <iomanip>
#include <algorithm>
#include <fstream>

using namespace std;
using uchar = unsigned char;

int main(int liczba_argumentow, char* argumenty[])
{
    if (liczba_argumentow < 4)
    {
        cerr << "Użycie: " << argumenty[0] << " <ścieżka> <szer> <wys> <punkty>\n";
        return 1;
    }

    const int szer = atoi(argumenty[2]);
    const int wys = atoi(argumenty[3]);
    const int iteracje = atoi(argumenty[4]);

    ofstream plik(argumenty[1], ios::out | ios::binary);
    if (!plik.is_open())
    {
        cout << "Nie można utworzyć pliku\n";
        return 2;
    }

    uchar** obrazek = new uchar*[wys];
    for (int w = 0; w < wys; ++w)
    {
        obrazek[w] = new uchar[szer]{};
    }

    // Początkowe współrzędne punktu
    float x = 0.0, y = 0.0;
    const float przesuniecie_k = szer / 2.0f;
    const float przesuniecie_w = 50;
    const float skalowanie_k = przesuniecie_k / 3;
    const float skalowanie_w = (wys - 100) / 10.f;

    for (int i = 0; i < iteracje; ++i) {
        float nast_k, nast_w;
        int r = rand()%100;

        // Wybór funkcji na podstawie losowej wartości r
        if (r < 1) {
            nast_k = 0.0f;
            nast_w = 0.16f * y;
        } else if (r < 86) {
            nast_k = 0.85f * x + 0.04f * y;
            nast_w = -0.04f * x + 0.85f * y + 1.6f;
        } else if (r < 93) {
            nast_k = 0.2f * x - 0.26f * y;
            nast_w = 0.23f * x + 0.22f * y + 1.6f;
        } else {
            nast_k = -0.15f * x + 0.28f * y;
            nast_w = 0.26f * x + 0.24f * y + 0.44f;
        }
        // Skalowanie i przesunięcie do rozdzielczości obrazu
        int px = static_cast<int>(skalowanie_k * nast_k + przesuniecie_k);
        int py = static_cast<int>(skalowanie_w * nast_w + przesuniecie_w);

        if (px >= 0 && px < szer && py >= 0 && py < wys) {
            int wart = obrazek[wys - 1 - py][px] + 20;
            obrazek[wys - 1 - py][px] = wart > 255 ? 255 : wart;  // zwiększ jasność punktu
        }

        x = nast_k;
        y = nast_w;
    }

    plik << "P5\n" << szer << " " << wys << "\n" << "255\n";
    for (int w = 0; w < wys; ++w)
    {
        for (int k = 0; k < szer; ++k)
        {
            plik.put(obrazek[w][k]);
        }
    }
    plik.close();

    for (int w = 0; w < wys; ++w)
    {
        delete [] obrazek[w];
    }
    delete [] obrazek;

    return 0;
}
