#include <bits/stdc++.h>
using namespace std;

int main()
{
/*
    set có 2 đặc tính:
        + tự động sắp xếp lại các phần tử
        + không có bất kì giá trị trùng lặp
*/
/*
    set<int> se;
    se.insert(1);
    se.insert(1);
    se.insert(3);
    se.insert(4);
    se.insert(2);
    cout << se.size() << '\n';
    
    for(int x : se){
        cout << x << " ";
    }

    cout << '\n';

    for(auto i = se.begin(); i != se.end(); i++){
        cout << *i << " ";
    }
*/

    set<int> a;

    int n; 
    cin >> n;

    for(int i = 0; i < n; i++){
        int x;
        cin >> x;

        a.insert(x);
    }

    auto it = a.find(3);
    if(it == a.end()){
        cout << "not found\n";
    }
    else{
        cout << "found\n";
    }

    a.erase(1);

    for(int x : a){
        cout << x << " ";
    }    

    return 0;   
}