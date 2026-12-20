#include <iostream>
#include <string>
using namespace std;

const int M = 1009;     //số nguyên tố

struct Node{
    string username;
    string pass;
    Node* next;
};

Node* table[M];

void createEmptyList(){
    for(int i = 0; i < M; i++){
        table[i] = nullptr;
    }
}

// ---------- hàm băm: string -> chỉ số [0, M-1] ----------
int hashFunc(const string& key){
    unsigned h = 0;

    for(char c : key){
        h = (h * 37 + c) % M;
    }

    return h;
}

// ---------- tìm node theo username ----------
Node* search(const string& user){
    int idx = hashFunc(user);

    for(Node* p = table[idx]; p != nullptr; p = p->next){
        if(p->username == user){
            return p;
        }
    }

    return nullptr;
}

void insert(const string& user, const string& pass){
    Node* p = search(user);
    if(p != nullptr){
        p->pass = pass;
        return;
    }

    int idx = hashFunc(user);
    Node* q = new Node();
    q->username = user;
    q->pass = pass;
    q->next = table[idx];
    table[idx] = q;
}

void clearTable(){
    for(int i = 0; i < M; i++){
        Node* p = table[i];

        while(p != nullptr){
            Node* temp = p;
            p = p->next;
            delete temp;
        }

        table[i] = nullptr;
    }
} 

int main()
{
    createEmptyList();

    int m, n;   //số lần nhập tài khoản, số lần tìm kiếm
    cin >> m >> n;

    for(int i = 0; i < m; i++){
        string u, p;
        cin >> u >> p;

        insert(u, p);
    }

    for(int i = 0; i < n; i++){
        string u;
        cin >> u;

        Node* ans = search(u);
        
        if(ans != nullptr){
            cout << ans->username << ": " << ans->pass << '\n';
        }
        else{
            cout << "Can't found" << '\n';
        }
    }

    clearTable();

    return 0;
}