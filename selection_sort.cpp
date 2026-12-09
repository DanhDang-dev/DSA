#include <iostream>
#include <algorithm>
using namespace std;

int main()
{   
    int n = 5;
    int a[n] = {2, 9, 0, 5, 8};

    int count = 0;

    for(int i = 0; i < n - 1; i++){
        int min = i;

        for(int j = i + 1; j < n; j++){
            if(a[j] < a[min]){
                min = j;
            }
        }
        
        swap(a[i], a[min]);

    }

    for(int i = 0; i < n; i++){
        cout << a[i] << ' ';
    }

    return 0;
}