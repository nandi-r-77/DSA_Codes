#include "SparseMatrix.h"
#include <iostream>

using namespace std;

void SparseMatrix::CreateSparseMatrix() {
	this->E = new Element[this->numOfElements];
	cout << "Enter the row number, column number and the value separated by space, (Note the index is Zero based) " << endl;
	for (int i = 0; i < this->numOfElements; i++) {
		int tempRow, tempColumn, tempValue;
		cin >> tempRow >> tempColumn >> tempValue;
		if ((tempRow > this->m) || (tempColumn > this->n)) {
			cerr << "Entered column or Row is greater than the dimensions, please enter valid input " << endl;
			return;
		}

		E[i].i = tempRow;
		E[i].j = tempColumn;
		E[i].x = tempValue;
	}
}

void SparseMatrix::Display() {
	int k = 0;
	for (int i = 0; i < this->m; i++) {
		for (int j = 0; j < this->n; j++) {
			if ((i == E[k].i) && (j == E[k].j)) {
				cout <<" " <<  E[k++].x << " ";
			}
			else {
				cout << " 0 ";
			}
		}
		cout << endl;
	}
}

void SparseMatrix::Add(const SparseMatrix& other) {
	if ((this->m != other.m) || (this->n != other.n)) {
		cerr << "Cannot add, Dimensions must be same " << endl;
		return;
	}
	SparseMatrix sum(this->m, this->n, 0);
	sum.E = new Element[this->numOfElements + other.numOfElements];
	int i = 0, j = 0, k = 0;
	while ((i < this->numOfElements) && (j < other.numOfElements)) {
		if (E[i].i < other.E[j].i) { // If row of s1 is smaller than s2, then copy the s1 element into sum (including row,column and value)
			sum.E[k++] = E[i++];
		}
		else if (E[i].i > E[j].i) { // If row of s1 is greater than s2, then copy s2 element into sum[k]
			sum.E[k++] = other.E[j++];
		}
		else {
			if (E[i].j < other.E[j].j) { // Check Column , if S1 column size is smaller then copy s1 into sum[k]
				sum.E[k++] = E[i++];
			}
			else if (E[i].j > other.E[j].j) { // Copy S2 into sum, if s1 is greater than s2
				sum.E[k++] = other.E[j++];
			}
			else {
				sum.E[k] = other.E[i];
				sum.E[k++].x = this->E[i++].x + other.E[j++].x;
			}
		}
	}
	while (i < this->numOfElements) {
		sum.E[k++] = E[i++];
	}
	while (j < other.numOfElements) {
		sum.E[k++] = other.E[j++];
	}
	sum.numOfElements = k;
	cout << "Displaying sum matrix " << endl;
	sum.Display();
}

int main() {
	SparseMatrix s(3,3,2);
	s.CreateSparseMatrix();
	s.Display();

	SparseMatrix s2(3,3,3);
	s2.CreateSparseMatrix();
	s2.Display();
	
	s.Add(s2);
}