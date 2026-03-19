#include <iostream>
#include <fstream>
using namespace std;

int main(){
      string word;
      cout << "What word are u looking for?" << endl;
      cin >> word;
      ifstream czytany_plik;
      czytany_plik.open("romeo_and_juliet.txt");
      if (!czytany_plik.is_open()){
            cerr << "Nieudało się otworzyć pliku" << endl;
            return 1;
      }
      int count = 0;
      string line;
      while (getline(czytany_plik, line)){
            size_t pos = 0;//pozycja szukanego slowa
            //jesli uda sie znalezc to slowo to zwraca indeks od ktorego sie zaczyna i daje coutn ++ i przesuwa sie o length, jak nie znajdzie to po prostu skip
            while ((pos = line.find(word,pos))!= string::npos){
                  count++;
                  pos += word.length();
            }
      }
      cout << "To słowo wysąpiło " << count << " razy" << endl;
      return 0;
}