#include <iostream>
#include <vector>
using namespace std;

int binarySearch(const vector<int>& arr, int target, int left,int right){
      if (left > right)return -1;

      int mid = left + (right - left)/2;

      if (arr[mid] == target) return mid;
      if (arr[mid] < target){
            return binarySearch(arr,target,mid +1, right);
      }
      else{
            return binarySearch(arr,target,left, mid-1);
      }
}


int main() {

    std::vector<int> numbers = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int target1 = 23;
    int index1 = binarySearch(numbers, target1,0, numbers.size()-1);
    if (index1 != -1) {
        std::cout << "Znaleziono " << target1 << " na indeksie: " << index1 << std::endl;
    } else {
        std::cout << "Nie znaleziono " << target1 << std::endl;
    }
    int target2 = 4;
    int index2 = binarySearch(numbers, target2,0, numbers.size()-1);
    if (index2 != -1) {
        std::cout << "Znaleziono " << target2 << " na indeksie: " << index2 << std::endl;
    } else {
        std::cout << "Nie znaleziono " << target2 << std::endl;
    }
    return 0;
}