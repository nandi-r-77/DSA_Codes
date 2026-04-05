#pragma once
#include <vector>
#include <iostream>

class Node {
public:
	int data;
	Node* next;

	Node(int value) : data{ value }, next{ nullptr } {

	}
};

class LinkedList
{
private:
	Node* head;

public:
	LinkedList() : head{ nullptr } {

	}

	~LinkedList() {
		Node* current = head;
		while (current != nullptr) {
			Node* temp = current->next;
			delete current;
			current = temp;
		}
	}

	// Basic ADT operations
	void InsertAtEnd(int val);
	void InsertAtPosition(int val, int pos);
	void DeleteByValue(int val);
	void DeleteByPosition(int pos);
	Node* Search(int val);
	void Reverse();
	void Display();
	void Create(std::vector<int>& arr);
	bool hasLoop();
};


