#include <iostream>
#include <fstream>
#include <chrono>
#include <iomanip>
using namespace std;

void zamien(int &a, int &b){
      int temp = a;
      a = b;
      b = temp;
}
//O(n^2)
void babelkowe(int* tab, int n){
    for (int i =0; i < n-1; i++){
        for (int j = 0; j < n -i -1; j++){
            if (tab[j] > tab[j+1]){
                int temp = tab[j];
                tab[j] = tab[j+1];
                tab[j+1] = temp;
            }
        }
    }
}

//O(n^2)
void wstawianie(int* tab, int n){
    for (int i =1; i < n; i++){
        int klucz = tab[i];
        int j = i - 1;
        while (j>=0 && tab[j] > klucz){
            tab[j+1] = tab[j];
            j-=1;
        }
        tab[j+1] = klucz;
    }
}

//O(n^2)
void wybieranie(int* tab, int n){
    for (int i = 0; i < n-1; i++){
        int min_indx = i;
        for (int j = i +1; j < n; j++){
            if (tab[j] < tab[min_indx]){
                min_indx = j;
            }
        }
        if (min_indx != i){
            int temp = tab[i];
            tab[i] = tab[min_indx];
            tab[min_indx]= temp;
        }
    }
}

//sortowanie przez scalanie - merge sort
//O(n*log(n))
void scalanie_pom(int* tab, int lewy, int srodek, int prawy){
    int n1 = srodek - lewy +1;
    int n2 = prawy - srodek;
    int* L = new int[n1];
    int* R = new int [n2];
    for (int i =0; i < n1; i++) L[i] = tab[lewy+i];
    for (int j = 0; j < n2; j++) R[j] = tab[srodek+ 1+j];
    int i = 0;
    int j = 0;
    int k = lewy;
    while (i < n1 && j < n2){
        if (L[i] <= R[j]){
            tab[k] = L[i];
            i++;
        }
        else{
            tab[k] = R[j];
            j++;
        }
        k++;
    }
    while (i <n1){
        tab[k] = L[i];
        i++;
        k++;
    }
    while (j < n2){
        tab[k] = R[j];
        j++;
        k++;
    }
    delete[] L;
    delete[] R;
}

void scalanie(int* tab, int lewy, int prawy){
    if (lewy < prawy){
        int srodek = lewy + (prawy - lewy)/2;
        scalanie (tab, lewy, srodek);
        scalanie (tab, srodek+1, prawy);
        scalanie_pom(tab, lewy, srodek, prawy);
    }
}

//Heap sort - stogowe/przez kopcowanie
//O(n*log(n))
void kopiec_napraw(int* tab, int n, int i){
    int najwiekszy = i;//korzeń
    int lewy = 2*i +1;//dziecko lewe
    int prawy = 2*i + 2;//dziecko prawe
    if (lewy < n && tab[lewy] > tab[najwiekszy]){
        najwiekszy = lewy;
    }
    if (prawy < n && tab[prawy] > tab[najwiekszy]){
        najwiekszy = prawy;
    }
    if (najwiekszy !=i){
        int temp = tab[i];
        tab[i] = tab[najwiekszy];
        tab[najwiekszy] = temp;
        kopiec_napraw(tab, n , najwiekszy);
    }
}


void stogowe(int* tab, int n){
    for (int i = n/2-1; i >=0; i--){
        kopiec_napraw(tab,n,i);
    }
    for (int i = n-1; i >0; i--){
        int temp = tab[0];
        tab[0] = tab[i];
        tab[i] = temp;
        kopiec_napraw(tab, i, 0);
    }
}
//O(n*log(n))
//szybkie
int partycjonuj(int* tab, int lewy, int prawy){
    int pivot = tab[prawy];
    int i = lewy-1;
    for (int j = lewy; j <=prawy-1; j++){
        if (tab[j] <= pivot){
            i++;
            int temp = tab[j];
            tab[j] = tab[i];
            tab[i]= temp;
        }
    }
    int temp = tab[i+1];
    tab[i+1] = tab[prawy];
    tab[prawy] = temp;
    return (i+1);
}

void szybkie(int* tab, int lewy, int prawy){
    if (lewy < prawy){
        int pi = partycjonuj(tab, lewy, prawy);
        szybkie(tab, lewy, pi-1);
        szybkie(tab, pi+1, prawy);
    }
}



int SWBR(int* tab, int n){
    int wynik = 0;
    for (int i =1; i < n; i++){
        wynik += abs(tab[i] - tab[i-1]);
    }
    return wynik;
}

int main(int argc, char* argv[]){
    if(argc != 3){
        cerr << "Niepoprawna liczba argumentów\n";
        return 1;
    }
    ifstream plik(argv[2]);
    if (!plik){
        cerr << "Nie udało się otworzyć pliku\n";
        return 1;
    }
    int n;
    plik >> n;
    int* tab = new int[n];
    int count = 0;
    for(int i = 0; i < n; ++i){
        if (!(plik >> tab[i])){
             return 1;
        }
        count++; 
    }
    int suma = 0;
    int swbr = SWBR(tab,n);
    cout << count << endl;;
    for (int i =0; i < n; i++){
        cout << tab[i] << " ";
        suma += tab[i];
    }
    cout << endl;
    cout << "Przed sortowaniem:\n";
    cout << "SL: " << suma << endl;
    cout << "SWBR: " << swbr << endl;
    string metoda = argv[1];
    auto start = chrono::high_resolution_clock::now();
    //żeby porównać trzeba zrzutowac na string
    if (metoda== "babelkowe"){
        babelkowe(tab,n);
    }
    else if (metoda== "wstawianie"){
        wstawianie(tab,n);
    }
    else if (metoda== "wybieranie"){
        wybieranie(tab,n);
    }
    else if (metoda== "scalanie"){//merge
        scalanie(tab, 0, n-1);
    }
    else if (metoda== "stogowe"){//heap
        stogowe(tab,n);
    }
    else if (metoda== "szybkie"){//quick
        szybkie(tab,0,n-1);
    }
    else{
        cout << "Niepoprawny wybór\n";
        return 1;
    }
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end-start);
    swbr = SWBR(tab,n);
    cout << "Po sortowaniu:\n";
    cout << "SL: " << suma << endl;
    cout << "SWBR: " << swbr << endl;
    cout << "Czas: " << fixed << setprecision(3) << duration.count() << " ms" << endl;
    for (int i =0; i < n; i++){
        cout << tab[i] << " ";
    }
    cout << endl;
    return 0;

}