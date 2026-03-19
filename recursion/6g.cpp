#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
using namespace std;

bool isPowerOfThree(int n){
      if (n <=0) return false;
      while (n%3==0){
            n/=3;
      }
      return n==1;
}
//0= czarny
//1= biały
void generujDywan(vector<vector<int>>& tab, int x, int y, int size){
      if (size <3) return;
      int sub_size = size/3;
      int srodek_x_start = x+ sub_size;
      int srodek_y_start = y+sub_size;
      for (int i = srodek_y_start; i < srodek_y_start+sub_size; i++){
            for (int j= srodek_x_start; j < srodek_x_start+sub_size; j++){
                  tab[i][j] = 1;
            }
      }
      for (int i =0; i < 3; i++){
            for (int j =0; j < 3; j++){
                  if (i==1 && j==1) continue;//srodkowy kwadrat pomijamy
                  int new_x = x+j*sub_size;
                  int new_y = y+i*sub_size;
                  generujDywan(tab,new_x,new_y, sub_size);
            }
      }
}

bool zapiszPGM(const string& filepath, const vector<vector<int>>& tab, int size){
      ofstream file(filepath);
      if (!file){
            cerr << "Nie można otworzyć pliku do zapisu"<< endl;
            return false;
      }
      file << "P2\n";
      file << size << " " << size << "\n";
      file << "1\n";//max value 0=czarny, 1=biały
      for (int i =0; i <size; i++){
            for (int j =0; j < size;j++){
                  file << tab[i][j] << " ";
            }
            file << "\n";
      }
      file.close();
      return true;
}

int main(int argc, char*argv[]){
      if (argc != 3){
            cerr << "Wymagane 2 argumenty\n";
            return 1;
      }
      int size;
      try{
            size = stoi(argv[1]);
      }catch(const exception &e){
            cerr << "Rozmiar musi być całkowity\n";
            return 1;
      }
      string filepath = argv[2];
      if (!isPowerOfThree(size)){
            cerr << "Rozmiar musi być potęgą liczby 3\n";
            return 1;
      }
      vector<vector<int>> tab(size,vector<int>(size,0));
      generujDywan(tab, 0,0,size);
      if (zapiszPGM(filepath, tab, size)){
            cout << "Udało się zapisać w pliku " << filepath << endl;
      }
      else{
            cout << "Nie udało się zapisać pliku." <<endl;
            return 1;
      }


}