#include <iostream>

using namespace std;

class Node {
public:
	int data;
	Node* next;

	Node(int data) : data{ data }, next{ nullptr } {

	}
};

class QueueList {
private:
	Node* front;
	Node* rear;

public:
	QueueList() : front{ nullptr }, rear{ nullptr } {

	}
	
	void enqueue(int val) {
		if (isFull()) {
			cerr << "Queue is full" << endl;
			return;
		}
		Node* newNode = new Node(val);
		if (rear == nullptr) {
			front = rear = newNode;
		}
		else {
			rear->next = newNode;
			rear = newNode;
		}
	}

	int dequeue() {
		if (isEmpty()) {
			cerr << "Queue is empty" << endl;
			return -1;
		}
		int x = front->data;
		Node* temp = front;
		front = front->next;
		if (front == nullptr) {
			rear = nullptr; // Important: update rear when queue becomes empty
		}
		delete temp;
		return x;
	}

	bool isEmpty() {
		return (front == nullptr);
	}

	bool isFull() {
		try {
			Node* newNode = new Node(0);
			delete newNode;
			return false;
		}
		catch (bad_alloc& e) {
			return true;
		}
	}
};