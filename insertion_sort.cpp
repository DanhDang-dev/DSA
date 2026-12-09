#include <iostream>
using namespace std;

int main()
{   
    int n = 5;
    int a[n] = {2, 9, 0, 5, 8};

    for(int i = 1; i < n; i++){
        int key = a[i];
        int j = i - 1;

        while(j >= 0 && a[j] > key){
            a[j + 1] = a[j];
            j = j - 1;
        }

        j += 1;
        a[j] = key;  
    }

    for(int i = 0; i < n; i++){
        cout << a[i] << ' ';
    }

    return 0;   
}