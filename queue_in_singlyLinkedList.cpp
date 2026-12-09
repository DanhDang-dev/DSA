#include <iostream>
using namespace std;

struct Node{
    int data;
    Node* next;
};

struct Queue{
    Node* front;
    Node* rear;
};

void createQueue(Queue& q){
    q.front = NULL;
    q.rear = NULL;
}

bool isEmpty(Queue& q){
    if(q.front == NULL){
        return true;
    }

    return false;   
}

//thêm một phần tử vào queue
void enQueue(Queue& q, int x){
    Node* p = new Node;

    p->data = x;
    p->next = NULL;

    if(q.front == NULL){
        q.front = p;
        q.rear = p;
    }
    else{
        q.rear->next = p;
        q.rear = p; 
    }
}

//lấy 1 phần tử ra khỏi queue
int deQueue(Queue& q, int& x){
    Node* p;

    if(isEmpty(q) == 0){
        p = q.front;
        x = p->data;
        q.front = q.front->next;

        //nếu ban đầu chỉ có 1 phần tử, sau deQueue thì queue rỗng  
        if(q.front == NULL){
            q.rear = NULL;
        }

        return 1;
    }

    return 0;
}

void printQueue(Queue& q){
    if(q.front == NULL){
        cout << "list's empty" << '\n';
    }
    else{
        Node* p = q.front;

        while(p != NULL){
            cout << p->data << ' ';
            p = p->next;
        }
    }

    cout << '\n';
}

int main(){
    Queue q;

    createQueue(q);

    enQueue(q, 1);
    enQueue(q, 2);
    enQueue(q, 3);

    printQueue(q);

    int x;
    deQueue(q, x);

    cout << "vua lay ra: " << x << endl;

    printQueue(q);

    return 0;
}