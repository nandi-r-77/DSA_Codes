#pragma once

class Node {
public:
	int data;
	Node* next;

	Node(int value) : data{ value }, next{ nullptr } {

	}
};

class Stack {
private:
	Node* top;

public:
	Stack() : top{ nullptr } {
	}

	~Stack() {
		Node* current = top;
		while (current != nullptr) {
			Node* temp = current->next;
			delete current;
			current = temp;
		}
		top = nullptr;
	}

	void push(int value);
	int pop();
	int peek();
	bool isFull();
	bool isEmpty();
	void display();
};
