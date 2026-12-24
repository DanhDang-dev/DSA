#include <iostream>
#include <map>
using namespace std;

int main()
{
    /*
        mp.size();
        mp.find(2);
        mp.erase(3);
        mp.count(2);
    */

    int a[] = {1, 2, 2, 3, 1, 1, 4};

    map<int, int> mp;

    for(int i = 0; i < sizeof(a)/sizeof(a[0]); i++){
        mp[a[i]]++;
    }

    for(auto u : mp){
        cout << u.first << " xuat hien " << u.second << " lan" << '\n';
    }

    return 0;
}