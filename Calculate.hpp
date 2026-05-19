#include "Matrix.hpp"

#ifndef CALCULATE_HPP
#define CALCULATE_HPP

using namespace std;

class Calculate{
	private:
		int index;
		Matrix * head;

	
	public:
		Calculate();
		~Calculate();

		void Store_Matrix(Matrix Matrix_input);

		void Matrix_Add(int first, int second);

		void RowReduce(int val);

		Matrix * findMatrix(int val);

		void printList();
		
		void dotProduct(int array_input[5], int num_index);

		void printOneMatrix(int index);

		//void eigenvectors();
};

#endif