#include <iostream>
#include <fstream>
#include <string>

using namespace std;
int dx[] = {0, 1, 0, -1};
int dy[] = {-1, 0, 1, 0};

bool rozwiaz_labirynt(int** labirynt, int w, int h, int x, int y, int end_x, int end_y) {
    if (x < 0 || y < 0 || x >= w || y >= h || labirynt[y][x] != 255) {
        return false;
    }
    labirynt[y][x] = 127;
    if (x == end_x && y == end_y) {
        return true;
    }
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (rozwiaz_labirynt(labirynt, w, h, nx, ny, end_x, end_y)) {
            return true;
        }
    }
    labirynt[y][x] = 255;
    return false;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cout << "Niepoprawna liczba argumentów\n";
        return 1;
    }

    ifstream input(argv[1], ios::binary);
    if (!input) {
        cerr << "Blad otwarcia pliku wejsciowego.\n";
        return 1;
    }
    string format;
    int w, h, max_val;
    input >> format >> w >> h >> max_val;
    input.ignore(1);

    if (format != "P5") {
        cerr << "To nie jest plik PGM P5.\n";
        return 1;
    }
    int** labirynt = new int*[h];
    for (int i = 0; i < h; i++) {
        labirynt[i] = new int[w];
    }

    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            labirynt[i][j] = input.get();
        }
    }
    input.close();
    int start_x = -1, start_y = -1;
    int end_x = -1, end_y = -1;

    //heurystyka- szukamy pierwszego białego pola jako start, ostatniego jako koniec (tylko przez krawedzie patrzymy)
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            // Jeśli to krawędź i jest białe
            if ((i == 0 || i == h-1 || j == 0 || j == w-1) && labirynt[i][j] == 255) {
                if (start_x == -1) {
                    start_x = j; start_y = i;
                } else {
                    end_x = j; end_y = i;
                }
            }
        }
    }

    //jeśli nie znaleziono wejścia/wyjścia to domyslnie ustawiamy
    if (start_x == -1 || end_x == -1) {
        start_x = 0; start_y = 0;
        end_x = w - 1; end_y = h - 1;
    }

    if (rozwiaz_labirynt(labirynt, w, h, start_x, start_y, end_x, end_y)) {
        cout << "Znaleziono rozwiazanie.\n";
    } else {
        cout << "Brak scieżki.\n";
    }
    ofstream output(argv[2], ios::binary);
    if (!output) {
        cerr << "Blad otwarcia pliku wyjsciowego.\n";
        return 1;
    }

    output << "P5\n" << w << " " << h << "\n" << max_val << "\n";
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            //rzutowanie na char dla zapisu binarnego
            output.put((char)labirynt[i][j]);
        }
    }
    output.close();
    return 0;
}