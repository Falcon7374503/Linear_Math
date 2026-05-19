
#include "Calculate.hpp"
#include "Matrix.hpp"
#include <iostream>

using namespace std;
	Calculate::Calculate(){ // Constructor, sets head to null and index to 0, which tracks the number of matrices in the linked list and allows for the search function to work properly.
		head = nullptr;
		index = 0;
	}
	
	Calculate::~Calculate() {
    Matrix* current = head;  

    while (current != nullptr) {
        next = current->getNext();
        delete current;
        current = next;
    	}
	}

	void Calculate::Store_Matrix(Matrix Matrix_input){ // Stores a matrix to the linked list. Returns a 

		if (head == nullptr){ // If the list is empty, set the head to the new matrix and return
			head = new Matrix();
			head->ImportMatrix(Matrix_input);
			head->setlist_index(0);
			return;		
		}
					
		Matrix * current = head;

		while (current->getNext() != nullptr) {
			current = current->getNext();
			}

		index += 1;	
		Matrix * nextNode = new Matrix();
		nextNode->ImportMatrix(Matrix_input);
		nextNode->setlist_index(index);
		
		current->setNext(nextNode);

	}

	Matrix * Calculate::findMatrix(int val){ // Searches the linked list for a matrix with the index val, which is assigned when the matrix is stored. Returns a pointer to the matrix if found, and returns nullptr if not found.
		Matrix * current = head;

		bool success = false; // A boolean used to track whether the matrix is found or not, which allows for proper error handling.
		while (current != nullptr && success == false){ // Traverse the list until the end or until the matrix is found
			if(current->returnIndex() == val){
				success = true;
			}
			else{
				current = current->getNext(); //traverse to the next matrix
			}
		}
		
		if (success == false){ 
			cerr << "Find Matrix Failed" << endl;
			return nullptr;
		}
		else{
			return current;
		}
	}
	

	void Calculate::Matrix_Add(int first, int second){ // Adds two matrices together, and stores the output in the linked list. 
		Matrix * temp_1 = findMatrix(first); // Search for the first matrix and store a pointer to it
		Matrix * temp_2 = findMatrix(second); // Search for the second matrix and store a pointer to it
		Matrix output;

		if(temp_1 != nullptr && temp_2 != nullptr){ // If both matrices are found, add them together and store the output in the linked list. Then print the output.
			for (int i = 0; i < temp_1->M_type(); i++){
				for(int j = 0; j < temp_1->M_type(); j++){
					double value = temp_1->returnVal(i,j) + temp_2->returnVal(i,j);
					cout << value << " - ";
					output.setMatrix_Index(i,j,value, temp_1->M_type());
				}
			}
			output.setType(temp_1->M_type());
			Store_Matrix(output); // store the output in the linked list
			output.printMatrix(); // print the output
			return;
		}

		else{
			throw 1;
		}

		return;
				
	}
		
	

	void Calculate::printList(){ // Prints the matrices in the linked list. Used for testing and debugging. Throws an exception if the list is empty.
		if (head == nullptr) {
			cerr << "List is empty" << endl;
			return;
		}
		Matrix * current = head;
				int count = 0;
				while (current != nullptr && count < 10){
					current->printMatrix();
					cout << endl;
					current = current->getNext();
					count += 1;
				}
				cout << endl;
	}
		
	void Calculate::RowReduce(int val ){ // Row reduces a matrix. The output is stored in the linked list.
		Matrix * inputMatrix_p = findMatrix(val); // Finds a matrix in the linked list
		Matrix stored_vals;

		if (inputMatrix_p == nullptr){
			throw std::runtime_error("Matrix was not found \n");
		}

		int matrix_size = inputMatrix_p->M_type(); // sets the type in the new matrix
		stored_vals.setType(matrix_size);
		
		double convert_v;

		for(int r = 0; r < matrix_size; r ++){ // Copies the stored data
			for(int c = 0; c < matrix_size; c++){
				convert_v = static_cast<double>(inputMatrix_p->returnVal(r,c));
				stored_vals.setMatrix_Index(r,c,convert_v,matrix_size);
			}
		}
		
	
		int row = 0;
		int pivot_row;
		int pivot_col;
		
		for (int column = 0; row < matrix_size && column < matrix_size; column ++){
			pivot_row = row;

			while (pivot_row < matrix_size && stored_vals.returnVal(pivot_row, column) == 0.0){
				pivot_row ++;
			}

			if(pivot_row == matrix_size){
				continue;
			}

			// Checks if the pivot value is in the first slot, if not, it swaps rows to get a non zero value in the pivot column
			if (pivot_row != row){ 
				stored_vals.swapRows(pivot_row,row);
			}

			double pivot = stored_vals.returnVal(row, column);
			
			// Normalizes the pivot row to make calculations easier
			for (int i = column; i< matrix_size; i++){ 
				convert_v = stored_vals.returnVal(row, i)/pivot;
				stored_vals.setMatrix_Index(row, i, convert_v, matrix_size);
			}

			// Eliminate rows below
			for (int lower = row + 1; lower < matrix_size; lower++) {
				double factor = stored_vals.returnVal(lower, column);
				
				for (int index = column; index < matrix_size; index++){
					convert_v = stored_vals.returnVal(lower,index) - factor*stored_vals.returnVal(row,index);
					stored_vals.setMatrix_Index(lower, index, convert_v, matrix_size);
				}
			}

   			row++;
		}			
		
		
		for (row = matrix_size-1; row >= 0; row--){
			pivot_col = 0;

			while(pivot_col < matrix_size && stored_vals.returnVal(row, pivot_col) == 0.0){ // Find Pivot Column
				pivot_col ++;
			}

			if (pivot_col == matrix_size){
				continue;
			}

			for (int upper = row - 1; upper >= 0; upper --){
				double factor = stored_vals.returnVal(upper,pivot_col);
				for( int i = pivot_col; i < matrix_size; i++){
					convert_v = stored_vals.returnVal(upper, i) - factor * stored_vals.returnVal(row, i);
					stored_vals.setMatrix_Index(upper, i, convert_v, matrix_size);
				}
			}

		}
	
		Store_Matrix(stored_vals);
		stored_vals.printMatrix();
		cout << endl << endl;
	}
	
	void Calculate::dotProduct(int array_input[5], int num_index){
		Matrix * temp_m = findMatrix(num_index); // Search for the first matrix and store a pointer to it
		
		int input_type = temp_m->M_type();
		int mult_num = 0;
		int new_num;
		
		Matrix stored_vals;

		for(int r = 0; r < input_type; r ++){
			mult_num = array_input[r];
			for(int c = 0; c < input_type; c++){
				new_num =  temp_m->returnVal(r,c) * mult_num;
				stored_vals.setMatrix_Index(r,c,new_num,input_type);
			}
		}
		
	}

	void Calculate::printOneMatrix(int index){
		Matrix * temp = findMatrix(index);

		if (temp == nullptr){
			throw 1;
		}

		temp->printMatrix();
	}

	
		


	