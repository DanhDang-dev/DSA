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

void mergeNodes(Node* parent, int i) {   // gộp child[i] + key[i] của cha + child[i+1]
    Node* a = parent->child[i];
    Node* b = parent->child[i + 1];

    a->key[a->n++] = parent->key[i];                       // key cha xuống
    for (int j = 0; j < b->n; j++) a->key[a->n + j] = b->key[j];
    if (!a->leaf)
        for (int j = 0; j <= b->n; j++) a->child[a->n + j] = b->child[j];
    a->n += b->n;
    delete b;

    for (int j = i; j < parent->n - 1; j++) {              // cha mất 1 key, 1 con
        parent->key[j] = parent->key[j + 1];
        parent->child[j + 1] = parent->child[j + 2];
    }
    parent->n--;
}

void fixUnderflow(Node* parent, int i) {   // child[i] đang thiếu key
    Node* c = parent->child[i];
    Node* left  = (i > 0) ? parent->child[i - 1] : nullptr;
    Node* right = (i < parent->n) ? parent->child[i + 1] : nullptr;

    if (left != nullptr && left->n > MIN_KEYS) {           // NHƯỜNG từ anh trái
        for (int j = c->n; j > 0; j--) c->key[j] = c->key[j - 1];
        if (!c->leaf)
            for (int j = c->n + 1; j > 0; j--) c->child[j] = c->child[j - 1];
        c->key[0] = parent->key[i - 1];                    // key cha xuống
        if (!c->leaf) c->child[0] = left->child[left->n];
        parent->key[i - 1] = left->key[left->n - 1];       // key anh trái lên
        left->n--;
        c->n++;
    }
    else if (right != nullptr && right->n > MIN_KEYS) {    // NHƯỜNG từ anh phải
        c->key[c->n] = parent->key[i];                     // key cha xuống
        if (!c->leaf) c->child[c->n + 1] = right->child[0];
        c->n++;
        parent->key[i] = right->key[0];                    // key anh phải lên
        for (int j = 0; j < right->n - 1; j++) right->key[j] = right->key[j + 1];
        if (!right->leaf)
            for (int j = 0; j < right->n; j++) right->child[j] = right->child[j + 1];
        right->n--;
    }
    else if (left != nullptr) mergeNodes(parent, i - 1);   // không ai dư: GỘP
    else mergeNodes(parent, i);
}

void removeRec(Node* node, int x) {
    int i = 0;
    while (i < node->n && x > node->key[i]) i++;
    bool found = (i < node->n && node->key[i] == x);

    if (node->leaf) {                          // xóa ở lá: dồn mảng
        if (!found) return;
        for (int j = i; j < node->n - 1; j++) node->key[j] = node->key[j + 1];
        node->n--;
        return;
    }

    if (found) {                               // key ở node trung gian
        Node* p = node->child[i];              // tìm phải nhất của cây con trái
        while (!p->leaf) p = p->child[p->n];
        int pred = p->key[p->n - 1];
        node->key[i] = pred;                   // thế mạng
        removeRec(node->child[i], pred);       // quy về xóa ở lá
    } else {
        removeRec(node->child[i], x);
    }

    if (node->child[i]->n < MIN_KEYS) fixUnderflow(node, i);   // xóa xong kiểm tra con
}

Node* remove(Node* root, int x) {
    if (root == nullptr) return nullptr;
    removeRec(root, x);
    if (root->n == 0) {                        // gốc hết key: con duy nhất lên làm gốc
        Node* old = root;
        root = root->leaf ? nullptr : root->child[0];
        delete old;
    }
    return root;
}

void printTree(Node* node, int level = 0) {
    if (node == nullptr) return;
    for (int i = 0; i < level; i++) cout << "    ";
    cout << "[";
    for (int i = 0; i < node->n; i++) {
        cout << node->key[i];
        if (i < node->n - 1) cout << " ";
    }
    cout << "]\n";
    if (!node->leaf)
        for (int i = 0; i <= node->n; i++) printTree(node->child[i], level + 1);
}

int main() {
    Node* root = nullptr;
    for (int x : {10, 20, 30, 40, 50, 60, 70, 80}) root = insert(root, x);
    printTree(root);                                   // hàm in ở file đầy đủ

    cout << search(root, 30) << " " << search(root, 35) << "\n";   // 1 0

    root = remove(root, 50);
    root = remove(root, 10);
    printTree(root);
    return 0;
}
