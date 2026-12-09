#include <iostream>
using namespace std;

struct Node{
    int data; //lưu dữ liệu của node
    Node* next; //con trỏ dùng để lưu địa chỉ node tiếp theo
};

struct LIST{
    Node* head;
    Node* tail;
};

// Khởi tạo danh sách rỗng trước
void createEmptyList(LIST& L){
    L.head = NULL;
    L.tail = NULL;
}

// Thêm Node vào đầu danh sách
void addHead(LIST& L, int x){
    Node* p = new Node();

    p->data = x;
    p->next = NULL;

    if(L.head == NULL){
        L.head = p;
        L.tail = p;
    }

    else{
        p->next = L.head;
        L.head = p;
    }
}

// In ra danh sách
void printList(LIST& L){
    if(L.head == NULL){
        cout << "Empty list" << endl;
    }
    else{
        Node* p = L.head;

        while(p != NULL){
            cout << p->data << ' ';
            p = p->next;
        }
    }

    cout << endl;
}

// Xóa một node
void remove_at_K(LIST& L, int k){
    //kiểm tra danh sách
    if(L.head == NULL || k <= 0){
        return;
    }

    //TH1: Xóa node đầu tiên
    Node* p = L.head;

    if(k == 1){
        L.head = p->next;

        if(L.head == NULL){
            L.tail = NULL;
        }

        delete p;
        return;
    }

    //TH2: Xóa node bất kỳ
    //Tìm node đứng trước node cần xóa
    Node* p1 = L.head;

    for(int i = 0; i < k - 2 && p1 != NULL; i++){
        p1 = p1->next;
    }
    
    if(p1 == NULL || p1->next == NULL){
        return;
    }

    //Xóa node
    Node* p2 = p1->next;
    p1->next = p2->next;

    if(p2 == L.tail){
        L.tail = p1;
    }
    
    delete p2;
}

int main()
{
    LIST L;

    createEmptyList(L);

    addHead(L, 1);
    addHead(L, 2);
    addHead(L, 3);
    addHead(L, 4);
    addHead(L, 5);

//  printList(L);

    remove_at_K(L, 2);

    printList(L);

    return 0;
}