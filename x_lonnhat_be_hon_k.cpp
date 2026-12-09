/*
Cho một mảng số nguyên gồm n phần tử. Gọi x là tổng của 2 phần tử bất kỳ trong mảng. 
Viết chương trình tìm x sao cho x có giá trị lớn nhất và x bé hơn k.
*/

#include <iostream>
#include <algorithm>
#include <windows.h>
using namespace std;

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    int n;
    int k;
    int arr[1000];

    cout << "Nhập số lượng phần tử: ";
    cin >> n;

    cout << "Nhập k: ";
    cin >> k;

    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }

    sort(arr, arr + n);

    int maxX = 0;
    int start = 0;
    int end =  n - 1;

    while(start < end){
        int x = arr[start] + arr[end];

        if(x < k){
            maxX = max(maxX, x);
            start++;
        }
        else{
            end--;
        }
    }

    cout << maxX;

    return 0;
}
