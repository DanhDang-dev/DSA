#include <bits/stdc++.h>
using namespace std;

int main()
{   
    //vector<int> v; v là vector rỗng

   vector<int> v(2, 100); // {100, 100}
    v.push_back(3); // {100, 100, 3}
    v.push_back(2); // {100, 100, 3, 2}
    v.push_back(1); // {100, 100, 3, 2, 1}
    v.push_back(0); // {100, 100, 3, 2, 1, 0}

/*     
    cout << v.size() << '\n';
    cout << v[2] << '\n';
*/

/*
    // Range base for loop
    for(int x : v){ 
        cout << x << " ";
    }
    cout << '\n';
*/

/*
    vector<int>::iterator u = v.begin();
    cout << *u << '\n';
    u += 2;
    cout << *u << '\n';

    vector<int>::iterator it;
    for(it = v.begin(); it != v.end(); it++){
        cout << *it << " ";
    }
*/

    vector<int> a;
    int n;
    cin >> n;
    
    for(int i = 0; i < n; i++){
        int tmp;
        cin >> tmp;
        a.push_back(tmp);
    }

    a.insert(a.begin() + 2, 100);

    for(int x : a){
        cout << x << " ";
    }

    return 0;
}