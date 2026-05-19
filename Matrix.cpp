//Matrix Class for computations

#include "Matrix.hpp"

#include <iostream>
#include <string>

using namespace std;
//Matrix class 
	Matrix::Matrix(){ // Constructor
		for(int i = 0; i < 5; i++){ // Sets the 5x5 matrix to 0
			for(int j = 0; j < 5; j++){
				array5[i][j] = 0.0;
			}
		}

		for(int i = 0; i < 3; i++){ // Sets the 5x5 matrix to 0
			for(int j = 0; j < 3; j++){
				array3[i][j] = 0.0;
			}
		}
		row_index = 0;
		col_index = 0;

		type = 0;		
		
		next_p = nullptr;
		list_index = 0;
		for (int i = 0; i < 3; i++){
			Matrix_span[i][0] = 0.0;
		}
		
		
	}

	Matrix::~Matrix() {
	}

	void Matrix::setlist_index(int val){ // Sets the index of the matrix in the linked list. Used as a sign post.
		list_index = val;
	}

	int Matrix::returnIndex(){ // Returns the index of the matrix in the linked list. Returned as a sign post.
		return list_index;
	}

	void Matrix::printSpan(){ // Prints the span of the
		for (int i = 0; i < 3; i ++ ){
			cout << Matrix_span[i][0] << endl;
		}
	}

	void Matrix::swapRows(int r1, int r2) {
    	int n = M_type();
    	for (int c = 0; c < n; c++) {
        	int temp = returnVal(r1, c);
        	setMatrix_Index(r1, c, returnVal(r2, c), n);
        	setMatrix_Index(r2, c, temp, n);
   		}
	}


	Matrix * Matrix::getNext(){ // Returns the pointer to the next matrix in the linked list. Used for traversal.
		return next_p;
	}

	void Matrix::setNext(Matrix * next_matrix){ // Sets the pointer to the next matrix in the linked list. Allows new Matrices to be added to the Matrixc
		next_p = next_matrix;
	}
	
	void Matrix:: setType(int val){ // Records whether the matrix holds a 3x3 or 5x5 matrix. 
		type = val;
	}

	void Matrix::add_one_val(int r, int c, double val, int type){ // Adds a value to the matrix at index r and c, depending on the type of matrix being stored. Used for computations.
		if (type == 5){
			array5[r][c] += val;
		}
		
		if (type == 3){
			array3[r][c] += val;
		}

		else{
			cerr << "return value failed";
		}
	}

	int Matrix::M_type(){ // returns what kind of array within the matrix holds values, 3x3 or 5x5.
		return type;
	}

	double Matrix::returnVal(int r, int c){ //Returns the value stored at index r and c.
		if (type == 5){
			return array5[r][c];
		}
		if (type == 3){
			return array3[r][c];
		}

		else{
			cerr << "return value failed";
			return -1;
		}
	}



	void Matrix::setMatrix_line(string line){ // Sets the matrix values correctly, catches negative values as well as positive.
		int length = line.length();

		int comma_count = 0;

		for (int i = 0; i < length; i++){
			if (line[i] == ','){
				comma_count += 1;
			}
		}

		string temp;
		int index = 0;
		
		if (comma_count == 4){ // If it is a 5 by 5 matrix, store it in the 5x5 Matrix
			type = 5;

			for (int i = 0; i < length; i++){
				
				if(line[i] != ','){
					temp += line[i];

				} 
				else{
					array5[row_index][index] = stoi(temp);
					temp = "";
					index +=1; 
				}

				
			}
			if (!temp.empty()){
				array5[row_index][index] = stoi(temp); // adds the last value to the matrix
			}

			row_index += 1;
		}
		
		
		
		else{ // If the length is anything else, it is a 3x3 matrix, and store in the 3x3 matrix instead.			
			type = 3;
			for (int i = 0; i < length; i++){
				
				if(line[i] != ','){
					temp += line[i];

				} 
				else{
					array3[row_index][index] = stoi(temp);
					temp = "";
					index +=1; 
				}

				
			}
			if (!temp.empty()){
				array3[row_index][index] = stoi(temp); // adds the last value to the matrix
			}

			row_index += 1;
		}
	}

	void Matrix::setMatrix_Index(int r, int c, double val, int input_type){ //Sets the value at index r and c to val, depending on the type of matrix being stored. Used for computations.
		if (input_type == 5){
			array5[r][c] = val;
		}

		if(input_type == 3){
			array3[r][c] = val;
		}
	}
	void Matrix::ImportMatrix(Matrix Matrix_input){ // Stores a output of a computation to a matrix
		type = Matrix_input.M_type();
		if (Matrix_input.M_type() == 5){ // Sets values of the 5x5 matrix to the values of the input matrix
			for(int i = 0; i < 5; i++){ 
				for(int j = 0; j < 5; j++){
					array5[i][j] = Matrix_input.returnVal(i, j);
				}
			}

			cout << "Success!" << endl;
		}

		else if (Matrix_input.M_type() == 3){ // Sets values of the 3x3 matrix to the values of the input matrix
			for(int i = 0; i < 3; i++){
				for(int j = 0; j < 3; j++){
					array3[i][j] = Matrix_input.returnVal(i, j);
				}
			}

			cout << "Success!" << endl;
		}

		else{
			cerr << "Importing matrix failed" << endl;
		}
	}

	void Matrix::printMatrix(){ // Prints one of the two stored matricies, depending on size
		cout << endl;
		cout << "Matrix " << list_index << endl;
		if (type == 5){
			for (int i = 0; i < 5; i++){
				if( i % 5){
					cout << endl;
				}
				
				for (int j = 0; j < 5; j++){
					cout << array5[i][j] << " ";
				}
			}
		}

		if (type == 3){
			for (int i = 0; i < 3; i++){
				if( i % 5){
					cout << endl;
				}

				for (int j = 0; j < 3; j++){
					cout << array3[i][j] << " ";
				}
			}
		
		
		}
	}


	