#include <stdio.h>
#include <stdlib.h>
#include "matrix.h"

int main(void)
{
	matrix* m1=read_matrix2();

	if (!m1)
	{
		free_matrix(&m1);
		fprintf(stderr,"Error: Invalid input!\n");
		return 100;
	}
	char operator1=read_operator(); // Read operator1
	if (operator1==0) // If only one matrix was provided, print it
	{
		print_matrix2(m1);
		free_matrix(&m1);
		return 0;
	}
	if (operator1==-1) // If operator is not valid, print error
	{
		fprintf(stderr,"Error: Invalid input!\n");
		free_matrix(&m1);
		return 100;	
	}

	matrix *m2=read_matrix2();  // Read matrix2
	if (!m2) // If input for matrix2 is invalid, print error
	{
		fprintf(stderr,"Error: Invalid input!\n");
		free_matrix(&m1);
		free_matrix(&m2);
		return 100;
	}
	while(1) {
        matrix *m3 = NULL;
        char operator2 = read_operator(); // Read operator2
        if (operator2 == -1)
        {
            fprintf(stderr, "Error: Invalid input!\n");
            free_matrix(&m1);
            free_matrix(&m2);
			return 100; // Added return here for completeness, though it would exit the loop eventually
        }
        if (operator2 != 0 && operator2 != -1) // If operator2 is valid, read matrix3
        {
            m3 = read_matrix2();
        }
        if ((operator1 == '+' || operator1 == '-') && operator2 == '*') // If operator2 has higher priority than operator1, perform operation between matrices 2 and 3 first
        {
            if (multiply_test(m2,m3)==0) // Check if matrices can be multiplied
            {
                fprintf(stderr, "Error: Invalid input!\n");
                free_matrix(&m1);
                free_matrix(&m2);
                free_matrix(&m3);
                return 100;
            }
            m2 = multiply_matrix(m2, m3); // Multiply the matrices
			free_matrix(&m3); // Free matrix3 as it's been consumed
        }
        else { // If operator1 has higher priority (or equal), perform operation between matrices 1 and 2
            if (operator1 == '+') // Addition
            {
                if (add_test(m1,m2)==0)
                {
                    fprintf(stderr, "Error: Invalid input!\n");
                    free_matrix(&m1);
                    free_matrix(&m2);
                    free_matrix(&m3);
                    return 100;
                }
                m1=add_matrix(m1,m2);
                m2 = m3; // m2 is now the next matrix to be calculated (m3)
            }
            if (operator1 == '-') { // Subtraction
                if (subtract_test(m1,m2)==0)
                {
                    fprintf(stderr, "Error: Invalid input!\n");
                    free_matrix(&m1);
                    free_matrix(&m2);
                    free_matrix(&m3);
                    return 100;
                }
                m1=subtract_matrix(m1,m2);
                m2 = m3; // m2 is now the next matrix
               
            }
            if (operator1 == '*') // Multiplication
            {
                if (multiply_test(m1,m2)==0)
                {
                    fprintf(stderr, "Error: Invalid input!\n");
                    free_matrix(&m1);
                    free_matrix(&m2);
                    free_matrix(&m3);
                    return 100;
                }
                m1=multiply_matrix(m1,m2);
                m2 = m3; // m2 is now the next matrix
            
            }
            operator1 = operator2; // operator2 moves to the first position
        }
        if (operator1 == 0) { // If there are no more operators, the calculation is finished, print result
            print_matrix2(m1);
            free_matrix(&m1);
            free_matrix(&m2);
            free_matrix(&m3);
            return 0;
        }
	}
}