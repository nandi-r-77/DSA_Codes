#include "Stack.h"
#include <iostream>
using namespace std;

void Stack::push(int value) {
	if (top == this->size - 1) {
		cerr << "Stack overflow" << endl;
		return;
	}
	this->s[++top] = value;
}

int Stack::pop() {
	int x = -1;
	if (top == -1) {
		cerr << "Stack underflow" << endl;
	}
	else {
		x = this->s[top--];
	}
	return x;
}

bool Stack::isFull() {
	return top == this->size - 1 ? true : false;
}

bool Stack::isEmpty() {
	return top == -1 ? true : false;
}

int Stack::peek(int position) {
	if (position < 1 || position > top + 1) {
		cerr << "Invalid position" << endl;
		return -1;
	}
	return this->s[top - position + 1];
}

int Stack::getTop() {
	if (isEmpty()) {
		cerr << "Stack is empty" << endl;
		return -1;
	}
	return s[top];
}


/*
class Stack {
    private:
        int size;
        int top;
        char* arr;
    public:
        Stack(int size) : size{size}, top{-1} {
            arr = new char[this->size];
        }
        ~Stack() {
            delete[] arr;
        }

        void push(char c);
        char pop();
        bool isEmpty();
        bool isFull();
};

void Stack::push(char c) {
    if(top >= size - 1) {
        cerr << "Stack overflow" << endl;
        return;
    }
    arr[++top] = c;
}

char Stack::pop() {
    char c = '0';
    if(top == -1) {
        cerr << "stack underflow" << endl;
        return c;
    }
    c = arr[top--];
    return c;
}

bool Stack::isEmpty() {
    return (top == -1) ? true : false;
}

bool Stack::isFull() {
    return (top == size - 1) ? true : false;
}

class Solution {
public:
    bool isValid(string s) {
        int capacity = s.size();
        Stack st(capacity);
        for(const char& c : s) {
            if( (c == '(') ||
                (c == '{') ||
                (c == '[')) {
                    st.push(c);
            }
            else if( (c == ')') ||
                     (c == '}') ||
                     (c == ']')) {
                        if(st.isEmpty())
                            return false;
                        char tempc = st.pop();
                        if( (c == ')') && (tempc == '(') ||
                            (c == ']') && (tempc == '[') ||
                            (c == '}') && (tempc == '{'))  {
                                continue;
                            }
                        else {
                            return false;
                        }
            }
        }
        return st.isEmpty() ? true : false;
    }
};
*/