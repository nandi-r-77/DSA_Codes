#include "QueueArray.h"
#include <iostream>

using namespace std;

template <typename T>
void QueueArray<T>::enqueue(T val) {
	if (isFull()) {
		cerr << "Queue full" << endl;
		return;
	}
	rear = (rear + 1) % capacity;
	Q[rear] = val;
	size++;
}

template <typename T>
T QueueArray<T>::dequeue() {
	if (isEmpty()) {
		cerr << "Queue is empty" << endl;
		return T();
	}
	T x = Q[front];
	front = (front + 1) % capacity;
	size--;
	if (size == 0) {
		front = 0;
		rear = -1;
	}
	return x;
}

template <typename T>
T QueueArray<T>::peek() {
	if (isEmpty()) {
		cerr << "Queue is empty" << endl;
		return T();
	}
	return Q[front];
}

template<typename T>
bool QueueArray<T>::isFull() {
	return size == this->capacity;
}

template <typename T>
bool QueueArray<T>::isEmpty() {
	return size == 0;
}

template class QueueArray<int>;