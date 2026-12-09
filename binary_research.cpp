#include <iostream>
using namespace std;

int binaryResearch(int a[], int n, int data){
    int start = 0;
    int end = n - 1;

    while(start <= end){
        int mid = start + (end - start)/2;

        if(a[mid] == data){
            return mid;
        }
        else if(a[mid] < data){
            start = mid + 1;
        }
        else{
            end = mid - 1;
        }
    }
    return -1;

}

int main()
{
    int a[] = {4, 9, 12, 18, 23, 31, 45};

    int kq = binaryResearch(a, 7, 23);

    cout << kq;

    return 0;
}

//ok mày
