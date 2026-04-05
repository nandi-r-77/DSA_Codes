#pragma once

#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Array {
private:
	int* A;
	int length;
	int size;
	void Swap(int* A, int* B);

public:
	Array() {
		this->length = 0;
		this->size = 50;
		A = new int[size]; // Array of size 50, for default constructor
	}

	Array(int size) {
		this->length = 0;
		this->size = size;
		A = new int[size];
	}

	~Array() {
		delete[] A;
	}

	// Create and Display

	void Create();
	void Display() const;

	// Append, Insert, Delete
	bool Append(int value);
	bool Insert(int value, int index);
	bool Insert(int value);
	bool Delete(int index);
	
	// Getters and Setters
	int GetElement(int index) const;
	void SetElement(int value, int index);
	int GetLength() const;

	// Sum, Min, Max and Avg
	int Sum() const;
	double Avg() const;
	int Min() const;
	int Max() const;
	void FindMaxAndMin();

	// Set operations
	Array Union(Array& B);
	Array Intersection(Array& B);
	Array Difference(Array& B);
	bool Membership(int value);

	// Sorting and Search
	bool isSorted() const;
	int LinearSearch(int element) const;
	int LinearSearchWithTransposition(int element);
	int LinearSearchWithMovetoHead(int element);
	int BinarySearch(int element) const;

	// Shift and Rotate Operations
	void LeftShift();
	void RightShift();

	void RightRotate();
	void LeftRotate();

	// Rearrange positive and negative numbers
	void Rearrange();

	// Merging two sorted arrays
	Array Merge(Array& B);

	// Reversing array
	void ReverseWithAdditionalArray();
	void Reverse();

	// Find missing elements
	// Use Hash method when array is unsorted or Negative numbers are included
	// Use Diff when array is sorted or range of array is huge or finding 1 or multiple missing element in sorted array
	int MissingElements();
	int MissingElementUsingDiff();
	void MultipleMissingElementsUsingDiff();

	// Find Duplicates
	// Use hash way when array is not sorted
	// Best for unsorted arrays, original array is not modified, space should not be problem in this case
	// Use helper map to store the number of elements present and its repetition
	// If its frequency is more than 1, print the elements as repeated.
	std::vector<int> DuplicatesUsingHashing();
	std::vector<int> DuplicatesUsingCompare();
	//void DuplicatesUsingCompare();

	// Find a pair of elements with sum k
	void FindPairOfElementsWithSumUsingHash(int target);
	void FindPairOfElementsWithSumUsingTwoLoops(int target);
};
