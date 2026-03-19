#include <iostream>
#include <vector>
using namespace std;
using lli = long long int;

vector<vector<lli>> stworzPodmacierz(const vector<vector<lli>>& macierz, int n, int p, int q){
      vector<vector<lli>> podmacierz(n - 1, vector<lli>(n - 1));
      int i_sub = 0;
      for (int i =0; i <n; i++){
            if (i==p){
                  continue;
            }
            int j_sub = 0;
            for (int j =0; j <n;j++){
                  if (j==q){
                        continue;
                  }
                  podmacierz[i_sub][j_sub] = macierz[i][j];
                  j_sub++;
            }
            i_sub++;
      }
      return podmacierz;
}

lli wyznacznik(const vector<vector<lli>>& macierz,int n){
      if (n==1) return macierz[0][0];
      lli det = 0;
      int znak = 1;
      for (int i =0; i < n; i++){
            vector<vector<lli>> podmacierz = stworzPodmacierz(macierz,n,0,i);
            det += znak*macierz[0][i]*wyznacznik(podmacierz,n-1);
            znak =-znak;
      }
      return det;
}


int main(){
      int n;
      cout << "Rozmiar: ";
      cin >> n;
      if (n<=0){
            cout << "Rozmiar musi byc dodatni." << endl;
            return 1;
      }
      vector<vector<lli>> macierz(n, vector<lli>(n));
      for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> macierz[i][j];
        }
      }
      lli wynik = wyznacznik(macierz,n);
      cout << "Wyznacznik: " << wynik;
      return 0;
}