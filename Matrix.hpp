#include <string>
using namespace std;

#ifndef MATRIX_HPP
#define MATRIX_HPP
//Class Matrix
class Matrix{
	private:
		double array5[5][5];
		double array3[3][3];
		int row_index;
		int col_index;

		double Matrix_span[3][1];

		int type;

		Matrix * next_p;		
		int list_index;

	public:
		Matrix();
		~Matrix();

		int M_type();

		double returnVal(int r, int c);

		void printSpan();

		void swapRows(int r1, int r2);

		void setMatrix_line(string line);

		void setMatrix_Index(int r, int c, double val, int input_type);
		
		void ImportMatrix(Matrix Matrix_input);

		void setlist_index(int val);

		int returnIndex();

		Matrix * getNext();

		void setType(int val);

		void add_one_val(int r, int c, double val, int type);

		void setNext(Matrix * next_node);

		Matrix * find_matrix(int val);

		Matrix returnMatrix();

		void printMatrix();
};
#endif