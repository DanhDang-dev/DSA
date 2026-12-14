#include <iostream>
using namespace std;

const int M = 3; //bậc của cây
const int MAX_Keys = M - 1;         //số lượng key tối đa
const int MIN_Keys = (M - 1)/2;     //số lượng key tối thiểu

struct Node{
    int n;              //số key hiện có
    int key[M];         //dư 1 ô để chứa tạm key bị tràn
    Node* child[M + 1]; //dư 1 ô tương ứng
    bool leaf;
};

Node* makeNode(bool leaf){
    Node* p = new Node();
    p->n = 0;
    p->leaf = leaf;
    for(int i = 0; i <= M; i++){
        p->child[i] = nullptr;
    }

    return p;
}

bool search(Node* node, int x){
    if(node == nullptr){
        return false;
    }

    int i = 0;
    while(i < node->n && x > node->key[i]){
        i++;
    }
    if(i < node->n && x == node->key[i]){
        return true;
    }
    if(node->leaf){
        return false;
    }

    search(node->child[i], x);
}

int main()
{


    return 0;
}