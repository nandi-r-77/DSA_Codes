#include "DiagonalMatrices.h"
#include <iostream>
using namespace std;

void DiagonalMatrices::Set(int i, int j, int x) {
	if (i == j) {
		A[i - 1] = x; // Because Array starts from 0, where as matrices starts from 1
	}
}

int DiagonalMatrices::Get(int i, int j) {
	if (i == j)
		return A[i - 1];
	else
		return 0;
}

void DiagonalMatrices::Display() {
	for (int i = 0; i < row; i++) {
		for (int j = 0; j < row; j++) {
			if (i == j) {
				cout << A[i] << " ";
			}
			else {
				cout << "0 ";
			}
		}
		cout << endl;
	}
}

int main() {
	DiagonalMatrices M(5); // 5 * 5 matrices
	M.Set(1, 1, 3);
	M.Set(2, 2, 6);
	M.Set(3, 3, 9);
	M.Set(4, 4, 12);
	M.Set(5, 5, 15);
	M.Display();
}