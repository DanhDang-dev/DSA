#include <iostream>
#include <unordered_set>
using namespace std;

int main()
{
    int a[] = {1, 2, 2, 3, 1, 4, 5, 5};

    unordered_set<int> se;

    for(int i = 0; i < sizeof(a)/sizeof(a[0]); i++){
        se.insert(a[i]);
    }

    cout << "So phan tu khac nhau: " << se.size() << '\n';

    for(int it : se){
        cout << it << ' ';
    }

    return 0;
}