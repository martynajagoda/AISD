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
            for (int i = 0; i < line.size(); i++){
                        bool okay = true;
                        for (int j = 0; j < word.size(); j++){
                              if (i +j >= line.size() || line[i+j] != word[j]){
                                    okay = false;
                                    break;
                              }
                        }
                        if (okay){
                              i += word.size()-1;
                              count++;
                        }
                  
            }
      }
      cout << "To słowo wysąpiło " << count << " razy" << endl;
      return 0;
}