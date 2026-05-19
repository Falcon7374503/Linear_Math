/*
	Author: Gabi Rauth Buncic
	Date created: 4/27/2025
	Purpose: Use matricies for Linear Algebra

	Borrowed code from Hash_function_trials
	Borrowed code from Lab04.cpp
	Borrowed code from Lab03.cpp
	Borrowed ideas for QR decomposition from a Mathmatica paper on Linear_Algebra 
		https://www.foo.be/docs-free/Numerical_Recipe_In_C/c2-10.pdf
*/

#include <iostream>
#include <fstream>
#include <string>

#include "Matrix.hpp"
#include "Calculate.hpp"

using namespace std;

void printMenu() {
	cout << "-----------------------------------------------" << endl;
	cout << "Enter a number to indicate what you want to do " << endl;
	cout << "0 to End the program" << endl;
	cout << "1 to Ingest data from text file and store it for use" << endl;
	cout << "2 to Print the stored matrices" << endl;
	cout << "3 to Pick a single stored Matrix by index to do single calculations with" << endl;
	cout << "4 to RowReduce the chosen Matrix as indicated above" << endl;
	cout << "5 to Pick two Matrices by index for which to do calulations that require two matrices" << endl;
	cout << "6 to Add two Matrices together" << endl;

	cout << "9 for Automated test Results" << endl;
};

void IngestData(string filename, Calculate * Computations){
	ifstream MathFile;

	MathFile.open(filename);

	if (!MathFile.is_open()) {
		exit(1);
	};

	Matrix Matrix_1;
	Matrix Matrix_2;
	Matrix Matrix_3;
	Matrix Matrix_4;

	string line;
	int count = 0;
	while(getline(MathFile, line)){
		if (count < 5){
			Matrix_1.setMatrix_line(line);
		}
		if (count > 4  && count < 10){
			Matrix_2.setMatrix_line(line);
		}
		if (count > 9 && count < 13){
			Matrix_3.setMatrix_line(line);
		}
		if (count > 12 && count < 16){
			Matrix_4.setMatrix_line(line);
		}
		
		count += 1;
	}

	Computations->Store_Matrix(Matrix_1);
	Computations->Store_Matrix(Matrix_2);
	Computations->Store_Matrix(Matrix_3);
	Computations->Store_Matrix(Matrix_4);

};



int main(int argc, char*argv[]){
	Calculate Computations;
	Calculate *Computations_p = &Computations;
	

	if (argc < 2) {
		cerr << "Missing file name.  Usage: ./Linear_Math.cpp <inputfile>" << endl;
		exit(1);   // minor error
	}

	string filename = argv[1];

	int option = 0;
	int selected_index = 0;
	int selected_index2 = 0;
	int selected_index3 = 0;
	
	
	cout << "\nWelcome to the Task Manager Program!!\n";

	// menu system
	do {
		printMenu();
	
		cout << "Enter number here: ";
		// this is an efficient way to ensure that the user enters a valid number
		while (!(cin >> option)) { // get the number and will loop if not a number to handle errors
			cin.clear();           // clears the error
			cin.ignore();          // ignores what was entered
			cout << "Sorry, that was not a valid option.  Try again\n";
			printMenu();
		}
		
		string temp_name;
		// easiest to use a switch since we have an integer
		switch (option) {
			case 0:
				cout << "Thanks for using the Task Manager Program!" << endl;
				break;
			case 1: 
				IngestData(filename, Computations_p);
				cout << "Ingesting Data\n";
				cout << endl;
				
				break;
			case 2:
				cout << "\nPrinting Data: \n";

				try{
					Computations.printList();
					cout << endl;
				}
				catch(const int){
					cerr << endl << "Could not open test file:" << filename << endl;
				}
	
				break;		
			case 3:
				
				cout << "Enter value to search by index: ";
				
				while (!(cin >> selected_index)) { // get the number and will loop if not a number to handle errors
					cin.clear();           // clears the error
					cin.ignore();          // ignores what was entered
					cout << "Sorry, that was not a valid option.  Try again\n";
					cout << "Enter value to search by index";
				}

				break;
			case 4:
				try{
					Computations.RowReduce(selected_index);
				}
				catch(const runtime_error& e){
					cerr << "Caught: " << e.what() << selected_index;
				}
				break;
			case 5:
				cout << "Enter first number here: ";
				
				while (!(cin >> selected_index2)) { // get the number and will loop if not a number to handle errors
					cin.clear();           // clears the error
					cin.ignore();          // ignores what was entered
					cout << "Sorry, that was not a valid option.  Try again\n";
					cout << "Enter number here: ";
				}

				cout << "Enter second number here: ";
				
				while (!(cin >> selected_index3)) { // get the number and will loop if not a number to handle errors
					cin.clear();           // clears the error
					cin.ignore();          // ignores what was entered
					cout << "Sorry, that was not a valid option.  Try again\n";
					cout << "Enter number here: ";
				}

				break;
			case 6:
				try{
					Computations.Matrix_Add(selected_index2,selected_index3);
				}
				catch(const int){
					cerr << "Could not successfully add";
				}
				break;
			case 9:
				IngestData(filename, Computations_p);
				
				cout << endl << "First Matrix: " << endl;
				try{
					Computations.printOneMatrix(1);
				}
				catch(const int){
					cerr << "Could not find the Matrix" << endl;
				}
					
				cout << endl << endl;

				cout << "Second Matrix: " << endl;
				try{
					Computations.printOneMatrix(1);
				}
				catch(const int){
					cerr << "Could not find the Matrix" << endl;
				}
					
				cout << endl << endl; 

				cout << "Matrcies added: " << endl;
				try{
					Computations.Matrix_Add(0,1);
				}
				catch(const int){
					cerr << "Could not find one or both Matrices. Matrix add failed" << endl;
				}
					
				cout << endl << endl << "Third Matrix: " << endl;
				try{
					Computations.printOneMatrix(3);
				}
				catch(const int){
					cerr << "Could not find the Matrix" << endl;
				}
					
				cout << endl << endl;

				cout << "Fourth Matrix: " << endl;
				try{
					Computations.printOneMatrix(4);
				}
				catch(const int){
					cerr << "Could not find the Matrix" << endl;
				}
					
				cout << endl << "First Matrix -- Reduced: " << endl;
				try{
					Computations.RowReduce(1);
				}
				catch(const int){
					cerr << "Could not successfully row reduce";
				}

				break;
			default:
				cout << endl;
				cout << "That is not a valid option" << endl;

				break;
		}  // end switch
	
	} while (option != 0);   // leaving the conditional evaluation for clarity 

	return 0;
	

}

