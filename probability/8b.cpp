#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cmath>
using namespace std;

int main(int argc, char* argv[]){
      if (argc!=3){
            cout << "Nieprawidłowa liczba argumentów\n";
            return 1;
      }
      ifstream input(argv[1], ios::binary);
      if (!input.is_open()){
            cout << "Nie można otworzyć plik\n";
            return 1;
      }
      ofstream output(argv[2], ios::binary);
      if (!output.is_open()){
            cout << "Nie można otworzyć pliku\n";
            return 1;
      }
      string format;
      int h,w, brightness;
      input >> format>>h >> w >> brightness;
      input.ignore();//przesuwa wskaznik bo zostaje na koncu lini z brightness
      int histogram[256]{};//histogram do zapisywanie ilosci wystapienia danej jasnosci
      unsigned char** image = new unsigned char*[h];
      for (int i = 0; i < h; i++){
            image[i] = new unsigned char[w];
            for (int j = 0; j < w; j++){
                  unsigned wartosc = input.get();
                  image[i][j] = wartosc;
                  histogram[wartosc]++;
            }
      }
      int dystrybuanta[256]{};
      int suma = 0;
      for (int i = 0; i < 256; i++){
            suma += histogram[i];
            dystrybuanta[i] = suma;
      }

      int min_niezerowa_dyst = 0;
      for (int wartosc: dystrybuanta){
            if (wartosc >0){
                  min_niezerowa_dyst = wartosc;
                  break;//pierwsza niezerowa i reszte break
            }
      }

      int pixels = h*w;
      unsigned char new_values[256]{};
      for (int i = 0; i <256;i++){
            //wzór na normalizację dystrybuanty
            auto val = 255.f * (dystrybuanta[i]-min_niezerowa_dyst)/(pixels-min_niezerowa_dyst);
            new_values[i] = static_cast<unsigned char>((round(val)));
      }
      for (int i = 0; i < h; i++){
            for (int j = 0; j < w; j++){
                  image[i][j] = new_values[image[i][j]];
            }
      }
      output << "P5\n" << h << " " << w << "\n" << "255\n";
      for (int i = 0; i < h; i++){
            for (int j = 0; j < w; j++){
                  output.put(image[i][j]);
            }
      }
      return 0;
}