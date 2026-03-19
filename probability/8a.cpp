#include <iostream>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <ctime>
#include <fstream>
#include <algorithm>
using namespace std;

int main(int argc, char* argv[]){
      if (argc!=5){
            cout << "Niepoprawna liczba argumentów\n";
            return 1;
      }
      string filename = argv[1];
      int w = atoi(argv[2]);
      int h = atoi(argv[3]);
      int n = atoi(argv[4]);
      if (w <= 0 || h <= 0 || n <=0){
            cout << "Szerokość, wysokość i liczba punktów muszą być dodatnie\n";
            return 1;
      }
      ofstream plik (argv[1], ios::out | ios::binary);
      if (!plik.is_open()){
            cout << "Nie udało się otworzyć pliku\n";
            return 1;
      }
      unsigned char** image = new unsigned char*[h];
      for (int i=0; i < h; i++){
            image[i] = new unsigned char[w];
            //mozna w tej samej petli inicjalizowac
            for (int j =0; j < w; j++){
                  image[i][j] = 0;
            }
      }
      float x = 0.0;
      float y = 0.0;
      const float przesuniecie_x = w/2.0f;
      const float przesuniecie_y = 50;
      const float skalowanie_x = przesuniecie_x/3;
      const float skalowanie_y = (h -100)/10.f;

      for (int i  =0; i < n; i++){
            float next_x, next_y;
            int r = rand()%100;
            //wzór
            if (r < 1) {
                  next_x = 0.0f;
                  next_y = 0.16f * y;
            } else if (r < 86) {
                  next_x = 0.85f * x + 0.04f * y;
                  next_y = -0.04f * x + 0.85f * y + 1.6f;
            } else if (r < 93) {
                  next_x = 0.2f * x - 0.26f * y;
                  next_y = 0.23f * x + 0.22f * y + 1.6f;
            } else {
                  next_x = -0.15f * x + 0.28f * y;
                  next_y = 0.26f * x + 0.24f * y + 0.44f;
            }
            int px = static_cast<int>(skalowanie_x* next_x + przesuniecie_x);
            int py = static_cast<int>(skalowanie_y*next_y +przesuniecie_y);
            if (px >=0 && px < w && py >=0 && py < h){
                  int value = image[h -1 -py][px]+20;
                  if (value > 255){
                        image[h-1-py][px] = 255;
                  }
                  else{
                        image[h-1-py][px]  = value;
                  }
            }
            x = next_x;
            y = next_y;
      }
      plik << "P5\n" << w << " " << h << "\n" << "255\n";
      for (int i = 0; i < h; i++){
            for (int j = 0; j <w; j++){
                  plik<< image[i][j];
            }
      }
      return 0;
}