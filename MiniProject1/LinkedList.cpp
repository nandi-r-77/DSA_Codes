#include "LinkedList.h"
#include <iostream>
using namespace std;

void LinkedList::Create(std::vector<int>& arr) {
	if (arr.size() == 0)
		return;
	Node* current = head;
	if (head == nullptr) {
		head = new Node(arr[0]);
		current = head;
	}
	for (int i = 1; i < arr.size(); i++) {
		Node* newNode = new Node(arr[i]);
		current->next = newNode;
		current = newNode;
	}
}

void LinkedList::Display() {
	Node* current = head;
	if (current == nullptr) {
		cerr << "No elements, head is pointing to null" << endl;
		return;
	}
	while (current != nullptr) {
		cout << current->data << endl;
		current = current->next;
	}
}

void LinkedList::DeleteByPosition(int pos) {
	if (pos <= 0) {
		cerr << "Invalid position" << endl;
		return;
	}
	Node* current = head;
	if (current == nullptr) {
		cerr << "No elements, head is pointing to null" << endl;
		return;
	}
	if (pos == 1) {
		// Deleting head
		Node* temp = head;
		head = head->next;
		delete temp;
		return;
	}

	int count = 1;
	Node* tail = nullptr;
	while ((current != nullptr) && (count < pos)) {
		count++;
		tail = current;
		current = current->next;
	}
	if (current == nullptr) {
		cerr << "Invalid position" << endl;
		return;
	}
	tail->next = current->next;
	delete current;
}

void LinkedList::DeleteByValue(int value) {
	Node* current = head;
	if (current == nullptr) {
		cerr << "No elements, head is pointing to null" << endl;
		return;
	}
	if (current->data == value) {
		// Deleting head
		current = head->next;
		delete head;
		head = current;
		return;
	}

	Node* tail = nullptr;
	while (current != nullptr) {
		if (value == current->data) {
			tail->next = current->next;
			delete current;
			return;
		}
		tail = current;
		current = current->next;

	}
	if (current == nullptr) {
		cerr << "No element found" << endl;
		return;
	}
}

void LinkedList::Reverse() {
	// Sliding pointers approach for reversing
	// Reverses the links not the data.
	Node* p = head;
	Node* q = nullptr;
	Node* r = nullptr;
	while (p != nullptr) {
		r = q;
		q = p;
		p = p->next;
		q->next = r;
	}
	head = q;
}

Node* LinkedList::Search(int val) {
	Node* current = head;
	while (current != nullptr) {
		if (current->data == val)
			return current;
		current = current->next;
	}
	return nullptr;
}

void LinkedList::InsertAtEnd(int value) {
	Node* current = head;
	Node* newNode = new Node(value);

	if (head == nullptr) {
		// If list is empty, new node becomes the head
		head = newNode;
		return;
	}

	while (current->next != nullptr) {
		current = current->next;
	}
	current->next = newNode;
}

void LinkedList::InsertAtPosition(int pos, int value) {
	if (pos <= 0)
		return;
	Node* current = head;
	Node* newNode = new Node(value);
	if (head == nullptr) {
		head = newNode;
		return;
	}

	if (pos == 1) {
		// Inserting at head
		newNode->next = head;
		head = newNode;
		return;
	}

	int count = 1;
	while ((current != nullptr) && count < pos -1) {
		count++;
		current = current->next;
	}
	if (current == nullptr) {
		cerr << "Invalid position: exceeds list length" << endl;
		delete newNode;  // Clean up to avoid memory leak
		return;
	}
	newNode->next = current->next;
	current->next = newNode;
}

bool LinkedList::hasLoop() {
	Node* fast = head;
	Node* slow = head;

	if (head == nullptr)
		return;

	while (fast != nullptr && fast->next != nullptr) {
		slow = slow->next;
		fast = fast->next->next;
		if (slow == fast)
			return true;
	}
	return false;
}