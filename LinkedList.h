#pragma once
#include <iostream>
#include <vector>

using namespace std;

class Node {
public:
	int data;
	Node* next;
	Node(int value) : data{ value }, next{ nullptr } {

	}
	Node() : data{ 0 }, next{ nullptr } {

	}
};

class LinkedList {
private:
	Node* head;
	Node* tail;
	void DisplayRecursively(Node* node);

public:
	LinkedList() {
		head = nullptr;
		tail = nullptr;
	}

	~LinkedList() {
		Node* current = head;
		while (current != nullptr) {
			Node* nextnode = current->next;
			delete current;
			current = nextnode;
		}
	}

	Node* getHead() {
		return head;
	}
	void Append(int value);
	void Create(std::vector<int>& arr);
	void Display();
	void DisplayRecursively();
	void CountAndSum();
	int RecursiveCount(Node* node);
	int RecursiveSum(Node* node);
	void MinAndMax();
	Node* Search(int key);
	Node* SearchWithMoveToHead(int key);
	void Insert(int value, int pos);
	// Inserting at the end
	void Insert(int val);
	// Insert in a sorted List
	void InsertInASortedList(int value);
	void Delete(int pos);
	bool isSorted();

	void DeleteDuplicateElements();
	void Reverse();
	void ReverseUsingAdditionalArray();
	void ReverseUsingRecursion(Node* q);
	void Concatenate(LinkedList& second);
	
	void Merge(LinkedList& second);
	bool CheckLoop();
};


