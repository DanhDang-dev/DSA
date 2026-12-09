#include <iostream>
using namespace std;

struct stackNode{
    int data;
    stackNode* next;
};

// Cấp phát bộ nhớ một node trên ngăn xếp
stackNode* newNode(int data){
    stackNode* p = new stackNode();
    p->data = data;
    p->next = NULL;
    return p;
}

//Hàm kiểm tra ngăn xếp có rỗng hay không
int isEmpty(stackNode* root){
    return !root;
}

// Hàm thêm phần tử vào ngăn xếp
stackNode* push(stackNode* root, int data){
    stackNode* p = new stackNode(data);

    p->next = root;
    root = p;

    return root;
}

// Xóa phần tử khỏi stack (pop)
stackNode* pop(stackNode* root){
    if(isEmpty(root)){
        return NULL;
    }

    stackNode* temp = root;
    root = root->next;

    delete temp;

    return root;    
}

// Lấy giá trị trên đỉnh stack (peek)
int peek(stackNode* root){
    if(isEmpty(root)){
        return INT_MIN;
    }

    return root->data;
}

int main()
{
    stackNode* root = NULL;
    
    root = push(root, 1);
    root = push(root, 2);
    root = push(root, 3);

    cout << peek(root);
    
    root = pop(root);

    cout << peek(root);

    return 0;
}