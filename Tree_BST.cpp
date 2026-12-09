#include <iostream>
using namespace std;

//cấu trúc của node
struct Node{
    int data;
    Node* left;
    Node* right;
};

//cấu trúc cây
struct Tree{
    Node* root;
};

//khởi tạo cây
void createTree(Tree& t){
    t.root = NULL;
}

//tạo node mới
Node* createNode(int x){
    Node* p = new Node;

    p->data = x;
    p->left = NULL;
    p->right = NULL;

    return p;
}

//thêm node vào tree
Node* insertNode(Node* root, int x){
    if(root == NULL){
        return createNode(x);
    }

    if(x < root->data){
        root->left = insertNode(root->left, x);
    }

    if(x > root->data){
        root->right = insertNode(root->right, x);
    }

    return root;
}

//tìm kiếm node
bool searchNode(Node* root, int x){
    if(root == NULL){
        return false;
    }

    if(root->data == x){
        return true;
    }

    if(x < root->data){
        return searchNode(root->left, x);
    }

    else if(x > root->data){
        return searchNode(root->right, x);
    }
}

//xóa node
Node* deleteNode(Node* root, int x){
    if(root == NULL){
        return NULL;
    } 

    //tìm node cần xóa
    if(x < root->data){
        root->left = deleteNode(root->left, x);
    }
    else if(x > root->data){
        root->right = deleteNode(root->right, x);
    }
    else{ 
        //TH1: 0 có node con bên trái
        if(root->left == NULL){
            Node* temp = root->right;
        
            delete root;

            return temp;

        }

        //TH2: 0 có node con bên phải
        else if(root->right == NULL){
            Node* temp = root->left;

            delete root;

            return temp;
        }

        //TH3: có 2 node con (Thay bằng Node lớn nhất trong cây con bên trái)
        else{
            Node* temp = root->left;

            while(temp->right != NULL){
                temp = temp->right;
            }

            //thay giá trị node cần xóa
            root->data = temp->data;

            //xóa node thay thế
            root->left = deleteNode(root->left, temp->data);

        }
    }

    return root;
}

//lowerbound(x): tìm giá trị lớn nhất nhưng nhỏ hơn x
int lowerbound(Node* root, int x){
    int ans = -1;

    while(root != NULL){
        if(x > root->data){
            ans = root->data;
            root = root->right; 
        }
        else{
            root = root->left;
        }    
    }

    return ans;
}

//upperbound(x): tìm giá trị nhỏ nhất nhưng lớn hơn x
int upperbound(Node* root, int x){
    int ans = -1;
    
    while(root != NULL){
        if(x < root->data){
            ans = root->data;
            root = root->left;
        }

        else{
            root = root->right;
        }
    }

    return ans;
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



    return 0;
}