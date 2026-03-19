//1.zaimplementowac metody sortowania i zmierzyc czas dla kazdej z nich 
#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>
#include <random>
#include <cstdlib>
#include <iomanip>
using namespace std;
using namespace std::chrono;

//sortowanie bąbelkowe O(n^2)
void bubbleSort(vector<int>& arr){
      int n = arr.size();
      for (int i = 0; i < n-1; i++){
            for (int j = 0; j < n-1-i; j++){
                  if (arr[j] > arr[j+1]){
                        int temp = arr[j];
                        arr[j] = arr[j+1];
                        arr[j+1] = temp;
                  }
            }
      }
}


//sortowanie przez wstawianie O(n^2)

void insertionSort(vector<int>& arr){
      int n = arr.size();
      for (int i = 1; i < n; i++){
            int key = arr[i];
            int j = i - 1;
            while (j>=0 && arr[j] > key){
                  arr[j+1] = arr[j];
                  j--;
            }
            arr[j+1] = key;
      }
}

//sortowanie przez wybieranie O(n^2)

void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n-1; i++) {
        int min_idx = i;
        for (int j = i+1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        swap(arr[i], arr[min_idx]);
    }
}

//sortowanie szybkie O(nlogn)//pesymistycznie O(n^2)

int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i+1], arr[high]);
    return i+1;
}

void quickSortHelper(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortHelper(arr, low, pi-1);
        quickSortHelper(arr, pi+1, high);
    }
}

// Quick Sort
void quickSort(vector<int>& arr) {
    quickSortHelper(arr, 0, arr.size()-1);
}


//sortowanie przez scalanie O(nlogn)

void merge(vector<int>& arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    vector<int> L(n1), R(n2);
    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

void mergeSortHelper(vector<int>& arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSortHelper(arr, l, m);
        mergeSortHelper(arr, m+1, r);
        merge(arr, l, m, r);
    }
}

// Merge Sort
void mergeSort(vector<int>& arr) {
    mergeSortHelper(arr, 0, arr.size()-1);
}

//sortowanie stogowe O(nlogn)

void heapify(vector<int>& arr, int n, int i) {
    int largest = i;
    int l = 2*i + 1;
    int r = 2*i + 2;

    if (l < n && arr[l] > arr[largest])
        largest = l;

    if (r < n && arr[r] > arr[largest])
        largest = r;

    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

// Heap Sort
void heapSort(vector<int>& arr) {
    int n = arr.size();

    for (int i = n/2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    for (int i = n-1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

vector<int> generateArray(int size){
      vector<int> nazwa;
      for (int i = 0; i <size; i++){
            nazwa.push_back(rand()% 3000);
      }
      return nazwa;
}

void wyswietl(const vector<int>& tablica){
      for (int i = 0; i < tablica.size(); i++){
            cout << setw(4) << tablica[i] << " ";
      }
      cout << endl;
}
//wskaznik do funkcji, która przyjmuje jako asrgument refereencje do wektora liczb calkowitych i nie zwraca zadnej wartosci 
//void bubbleSort(vector<int>& arr) { ... }
//void quickSort(vector<int>& arr) { ... }
//void mergeSort(vector<int>& arr) { ... }
///aaaaaaaaaaaaaaaaaa
//void (*sortFunction)(vector<int>&)
//void (bubbleSort (podawane nizej,wskaznik do niej))(vector<int<&arr)
//void bubbleSort vector<int>& arr
// measureSortingTime(bubbleSort, originalArray, "Bubble Sort");
void measureSortingTime(void (*sortFunction)(vector<int>&),vector<int> array, const string& sortingName){
      auto start = high_resolution_clock::now();
      sortFunction(array);
      auto stop = high_resolution_clock::now();
      auto duration = duration_cast<microseconds> (stop- start);
      cout << sortingName << "time: " << duration.count() << "microseconds" << endl;
}

int main(){
      srand(time(NULL));
      const int ARRAY_SIZE = 500;
      vector<int> originalArray = generateArray(ARRAY_SIZE);
      //wyswietl(originalArray);
      measureSortingTime(bubbleSort, originalArray, "Bubble Sort");
    measureSortingTime(insertionSort, originalArray, "Insertion Sort");
    measureSortingTime(selectionSort, originalArray, "Selection Sort");
    measureSortingTime(quickSort, originalArray, "Quick Sort");
    measureSortingTime(mergeSort, originalArray, "Merge Sort");
    measureSortingTime(heapSort, originalArray, "Heap Sort");
      return 0;
}
