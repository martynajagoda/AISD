#include <iostream>
#include <iomanip>
using namespace std;

int x_ruchy[] = {2,2,-2,-2,1,1,-1,-1};
int y_ruchy[] = {1,-1,1,-1,2,-2,2,-2};

void wypisz(int** tab, int n)
{
     for(int i = 0;  i< n; i++){
            for (int j = 0; j < n; j++){
                  cout << setw(4)<< tab[i][j];
            }
            cout << endl;
      }
}

bool skoczki(int** tab, int x, int y, int ruch,int n){
      for (int i =0; i < 8; i++){
            if (ruch > n*n){
                  return true;
            }
            int new_x = x+ x_ruchy[i];
            int new_y = y + y_ruchy[i];
            if (new_x<n && new_y<n && new_x >=0 && new_y >=0 && tab[new_x][new_y]==0){
                  tab[new_x][new_y] = ruch;
                  if (skoczki(tab,new_x, new_y, ruch+1,n)) return true;
                  tab[new_x][new_y] = 0;//jesli sie nie udalo znalezc to cofamy sie 
            }
      }
      return false;
}

int main(int argc, char* argv[]){
      if (argc!=4){
            cout << "Niepoprawna liczba argumentów\n";
            return 1;
      }
      int n = atoi(argv[1]);
      int x = atoi(argv[2]);
      int y = atoi(argv[3]);
      int** tab = new int*[n];
      for (int i=0; i < n; i++){
            tab[i] = new int[n];
            for (int j = 0; j < n; j++){
                  tab[i][j] = 0;
            }
      }
      tab[x][y] = 1;
      skoczki(tab,x,y,2,n);
      wypisz(tab, n);
      return 0;
}