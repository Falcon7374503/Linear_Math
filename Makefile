# Author: Gabi Rauth Buncic
# Date: April 29, 2026
# Purpose: Lab 07 Makefile
CC = g++
CFLAGS = -Wall -std=c++14

Linear_Math: Linear_Math.o Matrix.o Calculate.o
	$(CC) $(CFLAGS) Linear_Math.o Matrix.o Calculate.o -o Linear_Math

Linear_Math.o: Linear_Math.cpp Matrix.hpp Calculate.hpp
	$(CC) $(CFLAGS) -c Linear_Math.cpp

Matrix.o: Matrix.cpp Matrix.hpp
	$(CC) $(CFLAGS) -c Matrix.cpp

Calculate.o: Calculate.cpp Calculate.hpp
	$(CC) $(CFLAGS) -c Calculate.cpp

clean:
	rm *.o Linear_Math
