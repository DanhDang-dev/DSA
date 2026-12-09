#include <iostream>
using namespace std;

const int MAX = 10000;

typedef struct{
    char a[MAX];
    int front; //chỉ số phần tử đầu trong Queue
    int rear; //chỉ số phần tử cuối trong Queue
} Queue;

//khởi tạo queue
void createQueue(Queue& q){
    q.front = -1;
    q.rear = -1;
}

//kiểm tra queue rỗng
bool isEmpty(Queue& q){
    if(q.front == -1){
        return true;
    }

    return false;
}

//kiểm tra queue đầy
bool isFull(Queue& q){
    if(q.rear - q.front + 1 == MAX){
        return true;
    }

    return false;
}

//thêm một phần tử vào queue
void enQueue(Queue& q, char x){
    int f, r;

    if(isFull(q) == true){
        cout << "khong the them" << '\n';
    }
    else{
        if(q.front == -1){
            q.front = 0;
            q.rear = -1;
        }
        if(q.rear == MAX - 1){ //queue đầy ảo
            f = q.front;
            r = q.rear;

            for(int i = f; i <= r; i++){
                q.a[i - f] = q.a[i];
            }

            q.front = 0;
            q.rear = r - f;
        }

        q.rear++;
        q.a[q.rear] = x;
    }
}

//lấy một phần tử ra khỏi queue
bool deQueue(Queue& q, char& x){
    if(!isEmpty(q)){
        x = q.a[q.front];
        q.front++;

        if(q.front > q.rear){
            q.front = -1;
            q.rear = -1;
        }

        return 1;
    }

    cout << "queue rong" << '\n';

    return 0;
}

int main()
{
    Queue q;

    createQueue(q);

    enQueue(q, 'a');
    enQueue(q, 'b');
    enQueue(q, 'c');

    char x;
    deQueue(q, x);

    for(int i = q.front; i <= q.rear; i++){
        cout << q.a[i];
    }

    cout << '\n';

    cout << x;


    return 0;
}