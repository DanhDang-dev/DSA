#include <iostream>
#include <queue>
using namespace std;

struct Node{
    int data;
    Node* left;
    Node* right;
};

struct Tree{
    Node* root;
};

void createTree(Tree& t){
    t.root = NULL;
}

Node* createNode(int x){
    Node* p = new Node;

    p->data = x;
    p->left = NULL;
    p->right = NULL;

    return p;
}

Node* insertNode(Node* root, int x){
    if(root == NULL){
        return createNode(x);
    }

    if(x < root->data){
        root->left = insertNode(root->left, x);
    }

    else if(x > root->data){
        root->right = insertNode(root->right, x);
    }

    return root;
}

bool searchNode(Node* root, int x){
    if(root == NULL){
        return false;
    }

    if(root->data == x){
        return true;
    }

    if(x < root->data){
        searchNode(root->left, x);
    }
    
    return searchNode(root->right, x);
}

//CÁC CÁCH DUYỆT CÂY

//DFS: duyệt theo chiều sâu
//Inorder – LNR (Left – Node – Right). Với BST, LNR sẽ in ra các giá trị theo thứ tự tăng dần.
void LNR(Node* root){
    if(root != NULL){
        LNR(root->left);

        cout << root->data << ' ';

        LNR(root->right);   
    }
}

//Preorder – NLR (Node – Left – Right)
void NLR(Node* root){
    if(root != NULL){
        cout << root->data << ' ';

        NLR(root->left);

        NLR(root->right);
    }
}

//Postorder – LRN (Left – Right – Node)
void LRN(Node* root){
    if(root != NULL){
        LRN(root->left);

        LRN(root->right);

        cout << root->data << ' ';
    }
}

//BFS: duyệt theo chiều rộng
//sử dụng Queue
void BFS(Node* root){
    if(root == NULL){
        return;
    }

    queue<Node*> q;

    q.push(root);

    while(!q.empty()){
        Node* p = q.front();

        q.pop();

        cout << p->data << ' ';

        if(p->left != NULL){
            q.push(p->left);
        }

        if(p->right != NULL){
            q.push(p->right);
        }
    }
}

int main()
{
    Tree t;

    createTree(t);

    int a[] = {50, 30, 70, 20, 40};
    int size = sizeof(a) / sizeof(a[0]);

    for(int i = 0; i < size; i++){
        t.root = insertNode(t.root, a[i]);
    }

    LRN(t.root);


    return 0;
}