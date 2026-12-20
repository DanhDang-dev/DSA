#include <iostream>
#include <unordered_map>
using namespace std;

int main()
{
    unordered_map<int, float> mp;

    int n;
    cin >> n;

    for(int i = 0; i < n; i++){
        int a;
        float b;
        cin >> a >> b;

        mp[a] = b;
    }

    int q;
    cin >> q;

    for(int i = 0; i < q; i++){
        int mssv;
        cin >> mssv;

        auto it = mp.find(mssv);

        if(it != mp.end()){
            cout << it->second << '\n';
        }
        else{
            cout << "Not found" << '\n';
        }
    }

    return 0;
}