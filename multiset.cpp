#include <iostream>
#include <bits/stdc++.h>
using namespace std;

int main()
{
    //multiset: giống set nhưng chứa được ký tự trùng lặp

    int n;
    cin >> n;

    multiset<int> a;

    for(int i = 0; i < n; i++){
        int tmp;
        cin >> tmp;
        
        a.insert(tmp);
    }

    for(int x : a){
        cout << x << " ";
    }

    cout << '\n';

    auto it = a.find(2);
    cout << a.count(2) << '\n';

    return 0;
}