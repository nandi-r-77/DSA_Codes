#pragma once
template <typename T>
class QueueArray
{
private:
	int front;
	int rear;
	T* Q;
	int size;
	int capacity;

public:
	QueueArray(int capacity) : size{ 0 }, front{ 0 }, rear{ -1 }, capacity{ capacity } {
		Q = new T[capacity];
	}
	~QueueArray() {
		delete[] Q;
	}

	void enqueue(T val);
	T dequeue();
	T peek();
	bool isFull();
	bool isEmpty();
};

