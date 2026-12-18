#include <iostream>
using namespace std;

const int M = 3; //bậc của cây
const int MAX_KEYS = M - 1;         //số lượng key tối đa
const int MIN_KEYS = (M - 1)/2;     //số lượng key tối thiểu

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

    return search(node->child[i], x);
}

void splitChild (Node* parent, int i){
    Node* y = parent->child[i]; //Node bị tràn
    int mid = y->n/2;   //vị trí key giữa
    Node* z = makeNode(y->leaf);    //node mới chứa nửa phải

    for(int j = mid + 1; j < y->n; j++){
        z->key[z->n++] = y->key[j];
    }

    if(!y->leaf)
        for (int j = mid + 1; j <= y->n; j++) z->child[j - mid - 1] = y->child[j];

    int midKey = y->key[mid];
    y->n = mid;                          // y giữ nửa trái

    for (int j = parent->n; j > i; j--) {          // chừa chỗ trong cha
        parent->key[j] = parent->key[j - 1];
        parent->child[j + 1] = parent->child[j];
    }
    parent->key[i] = midKey;             // key giữa đi lên cha
    parent->child[i + 1] = z;
    parent->n++;
}

void insertRec(Node* node, int x){
    int i = 0;
    while (i < node->n && x > node->key[i]) i++;
    if (i < node->n && node->key[i] == x) return;  // trùng thì bỏ qua

    if (node->leaf) {
        for (int j = node->n; j > i; j--) node->key[j] = node->key[j - 1];
        node->key[i] = x;                          // chèn vào lá
        node->n++;
    } else {
        insertRec(node->child[i], x);              // đi xuống
        if (node->child[i]->n > MAX_KEYS)          // con bị tràn thì split
            splitChild(node, i);
    }
}

Node* insert(Node* root, int x) {
    if (root == nullptr) root = makeNode(true);
    insertRec(root, x);
    if (root->n > MAX_KEYS) {                      // gốc bị tràn: tạo gốc mới
        Node* newRoot = makeNode(false);
        newRoot->child[0] = root;
        splitChild(newRoot, 0);
        root = newRoot;
    }
    return root;
}


int main()
{


    return 0;
}