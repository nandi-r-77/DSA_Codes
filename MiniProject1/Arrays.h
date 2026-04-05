#pragma once

class Arrays
{
private:
	int* arr;
	int size;
	int length;

public:
	// Constructors and Destructors.
	Arrays() {
		this->size = 50;
		this->arr = new int[size];
		this->length = 0;
	}

	Arrays(int size) {
		this->size = size;
		this->arr = new int[size];
		this->length = 0;
	}

	~Arrays() {
		delete[] arr;
	}

	// Basic ADT
	bool Insert(int value);
	bool Insert(int value, int index);
	bool Append(int value);
	void Delete(int index); // Can also pass value
	void Swap(int& a, int& b);

	void ReverseArray();
	void ArrangeArray();
	void Merge(Arrays& other);

	// Sort and Search
	int Search(int key);
	bool isSorted();
	
	// Shift Operations
	void LeftShift();
	void RightShift();
	void LeftRotate();
	void RightRotate();

	// Getters
	int GetMin();
	int GetMax();
	int GetSum();
	int GetLength();
	double GetAvg();
	int Get(int index);

	// Setters
	void Set(int index, int value);

	// Helper Functions to create and display.
	void Create();
	void Display();
};

