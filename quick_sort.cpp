#include <iostream>
#include <algorithm>
using namespace std;

int Partition(int a[], int left, int right){
    int pivot = a[right];
    int id = left - 1;

    for(int i = left; i < right; i++){
        if(a[i] <= pivot){
            id++;
            swap(a[i], a[id]);
        }
    }

    id++;
    swap(a[id], a[right]);
    
    return id;
}


void QuickSort(int a[], int left, int right){
    if(left < right){
        int id_pivot = Partition(a, left, right);
        QuickSort(a, left, id_pivot - 1);
        QuickSort(a, id_pivot + 1, right);        
    }
}

int main()
{
    int n = 5;
    int a[n] = {7, 3, 8, 2, 5};

    QuickSort(a, 0, n - 1);

    for(int i = 0; i < n; i++){
        cout << a[i] << ' ';
    }

    return 0;
}