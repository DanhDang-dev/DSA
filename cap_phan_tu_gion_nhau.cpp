/*
Cho một mảng số nguyên gồm n phần tử. Viết hàm kiểm tra xem mảng đó có tồn tại cặp phần tử giống nhau hay không? 
Nếu có trả về 1, ngược lại trả về 0.
*/

#include <iostream>
using namespace std;

bool kiemTra(int arr[], int n){
    for(int i = 0; i < n; i++){
        for(int j = i + 1; j < n; j++){
            if(arr[i] == arr[j]){
                return true;
            }
        }
    }

    return false;
}

int main()
{
    int n;
    cin >> n;

    int arr[n];

    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }

    if(kiemTra(arr, n) == true){
        cout << 1;
    }
    else{
        cout << 0;
    }

    return 0;
}