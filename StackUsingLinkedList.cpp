// StackUsingLinkedList.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "StackUsingLinkedList.h"
using namespace std;

void Stack::push(int value) {
    Node* newNode = new Node(value);
    newNode->next = top;
    top = newNode;
}

int Stack::pop() {
    Node* current = top;
    if (current == nullptr) {
        cerr << "Stack is empty" << endl;
        return;
    }
    int tempdata = current->data;
    top = current->next;
    delete current;
    return tempdata;
}

int Stack::peek() {
    if (top == nullptr) {
        cout << "Stack is Empty" << endl;
        return -1;
    }

    return top->data;
}

bool Stack::isFull() {
    try {
        Node* temp = new Node(0);
        delete temp;
        return false;
    }
    catch (const std::bad_alloc&) {
        return true;
    }
}

void Stack::display() {
    Node* current = top;
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;
}


bool Stack::isEmpty() {
    return this->top == nullptr;
}

int main()
{
    Stack s1;
    s1.push(1);
    s1.push(2);
    s1.push(3);
    s1.push(4);

}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
