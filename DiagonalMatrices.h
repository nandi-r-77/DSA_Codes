#pragma once
class DiagonalMatrices
{
private:
	int* A;
	int row; // Row and Column are equal in Diagonal matrices
public:
	DiagonalMatrices() {
		this->A = new int[5];
		this->row = 5;
	}
	DiagonalMatrices(int row) {
		this->row = row;
		this->A = new int[row];
	}
	~DiagonalMatrices() {
		delete[] A;
	}

	void Set(int i, int j, int x);

	int Get(int i, int j);

	void Display();
};

