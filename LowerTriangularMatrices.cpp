#include "LowerTriangularMatrices.h"
#include <iostream>
using namespace std;

void LowerTriangularMatrices::Set(int i, int j, int x) {
	if (i >= j) {
		int index = ((i * (i - 1)) / 2) + j - 1;
		A[index] = x;
	}
}

int LowerTriangularMatrices::Get(int i, int j) {
	if (i >= j) {
		int index = ((i * (i - 1)) / 2) + j - 1;
		return A[index];
	}
	else {
		return 0;
	}
}

void LowerTriangularMatrices::Display() {
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			if (i >= j) {
				cout << Get(i,j) << " ";
			}
			else {
				//cout << Get(j, i) << " "; use for symmetric matrix
				cout << 0 << " ";
			}
		}
		cout << endl;
	}
}

int main() {
	LowerTriangularMatrices M(5); // 5 * 5 matrices
	M.Set(1, 1, 1);
	M.Set(2, 1, 2);
	M.Set(2, 2, 3);
	M.Set(3, 1, 4);
	M.Set(3, 2, 5);
	M.Set(3, 3, 6);
	M.Set(4, 1, 7);
	M.Set(4, 2, 8);
	M.Set(4, 3, 9);
	M.Set(4, 4, 10);
	M.Set(5, 1, 11);
	M.Set(5, 2, 12);
	M.Set(5, 3, 13);
	M.Set(5, 4, 14);
	M.Set(5, 5, 15);

	M.Display();
}