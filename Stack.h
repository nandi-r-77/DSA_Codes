#pragma once
class Stack
{
private:
	int size;
	int top;
	int* s;

public:
	Stack(int size) : size{ size }, top{ -1 } {
		s = new int[size];
	}

	~Stack() {
		delete[] s;
	}

	void push(int value);
	int pop();

	int peek(int position);
	bool isFull();
	bool isEmpty();

	int getTop();
};

