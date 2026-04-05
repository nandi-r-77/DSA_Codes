#include "QueueArray.h"
#include <iostream>
using namespace std;

int main() {
    QueueArray<int> q(3);

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);

    cout << q.dequeue() << endl; // 10
    cout << q.peek() << endl;    // 20

    q.enqueue(40);
    cout << q.dequeue() << endl; // 20
}

