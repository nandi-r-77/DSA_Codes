#include "Arrays.h"
#include <iostream>

using namespace std;

bool Arrays::Append(int value) {
	if (length >= size) {
		cerr << "Array size exceeds" << endl;
		return false;
	}
	arr[this->length++] = value;
	return true;
}

// Rearranges the array in negative and positive side
// Use two pointers
void Arrays::ArrangeArray() {
	int i = 0, j = length - 1;
	while (i < j) {
		while (i < j && arr[i] < 0) {
			i++;
		}
		while (i < j && arr[j] >= 0) {
			j--;
		}

		if (i < j) {
			Swap(arr[i], arr[j]);
			i++;
			j--;
		}
	}
}

void Arrays::Create() {
	int tempLength;
	cout << "Enter the number of elements in array: " << endl;
	cin >> tempLength;

	if (tempLength > size) {
		cerr << "Size is smaller than the number of elements needed to be stored" << endl;
		return;
	}
	this->length = tempLength;
	cout << "Enter the elements one by one " << endl;
	for (int i = 0; i < this->length; i++) {
		cin >> arr[i];
	}
}

// Once the array element is deleted the rest of the elements has to be moved to occupy the empty space.
// Start the loop from index and end it till the length.
void Arrays::Delete(int index) {
	for (int i = index; i < length - 1; i++) {
		arr[i] = arr[i + 1];
	}
	this->length--;
}

void Arrays::Display() {
	cout << "Displaying array elements of length: " << this->length << endl;
	for (int i = 0; i < length; i++) {
		cout << arr[i] << " ";
	}
	cout << endl;
}

int Arrays::Get(int index) {
	if (index < 0 || index >= length) {
		cerr << "Index out of bounds" << endl;
		return -1; 
	}
	return arr[index];
}

double Arrays::GetAvg() {
	return (double)GetSum() / (this->length);
}

int Arrays::GetLength() {
	return this->length;
}

int Arrays::GetMax() {
	int max = arr[0];
	for (int i = 1; i < length; i++) {
		if (max < arr[i]) {
			max = arr[i];
		}
	}
	return max;
}

int Arrays::GetMin() {
	int min = arr[0];
	for (int i = 1; i < length; i++) {
		if (min > arr[i]) {
			min = arr[i];
		}
	}
	return min;
}

int Arrays::GetSum() {
	int sum = 0;
	for (int i = 0; i < length; i++) {
		sum += arr[i];
	}
	return sum;
}

bool Arrays::Insert(int value) {
	if (length >= size) {
		cerr << "Cannot insert element array size exceeds" << endl;
		return false;
	}
	int i = length - 1;
	while (i >= 0 && arr[i] > value) {
		arr[i+1] = arr[i];
		i--;
	}
	arr[i + 1] = value;
	this->length++;
	return true;
}

bool Arrays::Insert(int value, int index) {
	if (length >= size) {
		cerr << "Cannot insert element array size exceeds" << endl;
		return false;
	}
	int i = length;
	for (; i > index; i--) {
		arr[i] = arr[i - 1];
	}
	arr[index] = value;
	this->length++;
	return true;
}

bool Arrays::isSorted() {
	for (int i = 0; i < length-1; i++) {
		if (arr[i] > arr[i + 1]) {
			return false;
		}
	}
	return true;
}

void Arrays::LeftRotate() {
	int temp = arr[0];
	for (int i = 1; i < length; i++) {
		arr[i - 1] = arr[i];
	}
	arr[length - 1] = temp;
}

void Arrays::RightRotate() {
	int temp = arr[length - 1];
	for (int i = length - 1; i > 0; i--) {
		arr[i] = arr[i - 1];
	}
	arr[0] = temp;
}

void Arrays::LeftShift() {
	for (int i = 1; i < length; i++) {
		arr[i - 1] = arr[i];
	}
	arr[length - 1] = 0;
}

void Arrays::RightShift() {
	for (int i = length - 1; i > 0; i--) {
		arr[i] = arr[i - 1];
	}
	arr[0] = 0;
}

void Arrays::Merge(Arrays& other) {
	Arrays C;
	int m = this->length;
	int n = other.length;

	int i = 0, j = 0, k = 0;
	while (i < m && j < n) {
		if (arr[i] < other.arr[j]) {
			C.arr[k++] = arr[i++];
		}
		else {
			C.arr[k++] = other.arr[j++];
		}
	}
	while (i < m) {
		C.arr[k++] = arr[i++];
	}
	while (j < n) {
		C.arr[k++] = other.arr[j++];
	}
	C.Display();
}

void Arrays::ReverseArray() {
	int i = 0, j = length - 1;
	while (i < j) {
		Swap(arr[i], arr[j]);
		i++;
		j--;
	}
}

void Arrays::Swap(int& a, int& b) {
	// Alternatively 
	// a = a ^ b;
	// b = a ^ b;
	// a = a ^ b;
	 int temp = a;
	 a = b;
	 b = temp;
}

int BinarySearch(int key, Arrays* obj) {
	int low = 0;
	int high = obj->GetLength() - 1;
	int mid;
	while (low <= high) {
		mid = (low + high) / 2;
		int value = obj->Get(mid);
		if (value == key) {
			return mid;
		}
		else if (value > key) {
			high = mid - 1;
		}
		else {
			low = mid + 1;
		}
	}
	return -1;
}

int LinearSearch(int key, Arrays* obj) {
	for (int i = 0; i < obj->GetLength(); i++) {
		if (obj->Get(i) == key) {
			return i;
		}
	}
	return -1;
}

int Arrays::Search(int key) {
	if (this->isSorted()) {
		return BinarySearch(key, this);
	}
	else {
		return LinearSearch(key, this);
	}
}

void Arrays::Set(int index, int value) {
	if (index < 0 || index >= length) {
		cerr << "Index out of bounds" << endl;
		return;
	}
	arr[index] = value;
}