#pragma once
class LowerTriangularMatrices
{
private:
	int* A;
	int n; // it is square matrix both m and n are equal

public:
	LowerTriangularMatrices() {
		this->n = 5;
		this->A = new int[n * (n + 1) / 2];
	}

	LowerTriangularMatrices(int n) {
		this->n = n;
		this->A = new int[n * (n + 1) / 2];
	}
	~LowerTriangularMatrices() {
		delete[] A;
	}

	void Set(int i, int j, int x);
	int Get(int i, int j);
	void Display();
};

