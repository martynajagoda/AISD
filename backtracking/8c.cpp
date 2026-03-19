#include <iostream>
using namespace std;

void wypisz(int* tab, int n){
      static int licznik = 0;
      for (int i = 0;  i< n; i++){
            for (int j  =0; j < n; j++){
                  if (tab[j] == i){
                        cout << "[]";
                  }
                  else{
                        if ((i+j)%2==0){
                              cout << "##";
                        }
                        else{
                              cout << "  ";
                        }
                  }
            }
            cout << endl;
      }
      cout << endl;
}

void hetmany(int* tab, int n, int row){
      if (row >= n){
            wypisz(tab, n);
            return;
      }
      for (int i  =0; i < n; i++){
            if (tab[i] == -1){
                  bool atak = false;
                  for (int j = 0; j < n; j++){
                        if (tab[j] != -1 && (abs(i -j)== row-tab[j])){
                              atak = true;
                              break;
                        }
                  }
                  if (!atak){
                        tab[i] = row;
                        hetmany(tab,n,row+1);
                        tab[i] = -1;//usuwamy hetmana z powrotem
                  }
            }
      }
}

int main(){
      cout << "N: ";
      int n;
      cin >> n;
      int* tab = new int[n];
      for (int i  =0; i < n; i++){
            tab[i] = -1;
      }
      hetmany(tab, n,0);
      return 0;
}