#pragma once
class SparseMatrix
{
private:
	// Representing one single element in a Sparse Matrix
	// I can use another class like
	// class Element {
	// public: 
	//		int i, j , x;
	// }
	// This way using private struct inside Sparse matrix is tightly coupled, by using other class it makes Element loosely coupled 
	// Can be expanded independently.
	struct Element {
		int i; // Stores the Row number of the element
		int j; // Stores the Column number of the element
		int x; // Stores the element itself
	};

	// Representing Sparse Matrix elements using Dimensions (m and n), number of non zero elements and the Element itself
	int m; // Stores the number of Row
	int n; // Stores the number of column
	int numOfElements; // Stores the total number of non zero elements
	struct Element* E; // Stores the element details including its Row and Column number and its value

public: 
	SparseMatrix(int m, int n, int numOfElements) {
		this->m = m;
		this->n = n;
		this->numOfElements = numOfElements;
	}
	
	~SparseMatrix() {
		delete[] E;
	}

	void CreateSparseMatrix();
	void Display();
	void Add(const SparseMatrix& other);
};


//class PolynomialFunction {
//public:
//    int coeff;
//    int expo;
//};
//
//class Equation {
//private:
//    int n;
//    PolynomialFunction* P;
//
//public:
//    Equation(int n) {
//        this->n = n;
//        P = new PolynomialFunction[n];
//    }
//
//    ~Equation() {
//        delete[]  P;
//    }
//
//    void Create() {
//        for (int i = 0; i < n; i++) {
//            cout << "Enter coefficient and exponent for term " << i + 1 << ": ";
//            cin >> P[i].coeff >> P[i].expo;
//        }
//    }
//
//    void Evaluation(int x) {
//        int sum = 0;
//        for (int i = 0; i < n; i++) {
//            sum += this->P[i].coeff * (pow(x, this->P[i].expo));
//        }
//        cout << sum << endl;
//    }
//};