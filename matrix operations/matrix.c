#include <stdio.h>
#include <stdlib.h>
#include "matrix.h"

_Bool read_matrix_dim (int *r, int *c);
_Bool read_matrix (int rows, int cols, int matrix[rows][cols]);

void *my_malloc (size_t size)
{
    void *ret=malloc(size);
    if (!ret)
    {
        fprintf(stderr, "ERROR: Cannot allocate memory!\n");
        exit(-1);
    }
    return ret;
}

static matrix *allocate_matrix(void) // function to allocate memory for the matrix structure
{
    matrix *ret=my_malloc(sizeof(matrix));
    ret->rows=0;
    ret->cols=0;
    ret->values=NULL;

return ret;
}

matrix* add_matrix (matrix *m1, matrix *m2) // addition
{
    matrix* ret=allocate_matrix();
    ret->cols=m1->cols;
    ret->rows=m1->rows;
    ret->values=my_malloc(ret->rows * ret->cols * sizeof(int)); // Allocate memory for values array
    for (int a=0;a<m1->rows * m1->cols;a++)
    {
        ret->values[a]=m1->values[a]+m2->values[a]; // Sum elements one by one
    }
    free_matrix(&m1);
    free_matrix(&m2);
    return ret;
}

matrix* subtract_matrix (matrix *m1, matrix *m2) // subtraction
{

    matrix* ret=allocate_matrix();
    ret->cols=m1->cols;
    ret->rows=m1->rows;
    ret->values=my_malloc(ret->rows * ret->cols * sizeof(int));
    for (int a=0;a<m1->rows * m1->cols;a++)
    {
        ret->values[a]=m1->values[a]-m2->values[a];
    }
    free_matrix(&m1);
    free_matrix(&m2);
    return ret;
}

matrix* multiply_matrix(matrix* m1, matrix* m2) // multiplication
{
    matrix* ret=allocate_matrix();
    ret->cols=m2->cols;
    ret->rows=m1->rows;
    ret->values=my_malloc(ret->rows * ret->cols * sizeof(int));
    for (int a=0;a<ret->rows * ret->cols;a++)
    {
        ret->values[a]=0;
        for (int b=0; b<m1->cols;b++)
        {
            ret->values[a]=ret->values[a]+m1->values[(a/ret->cols)*m1->cols+b] * m2->values[b*m2->cols+a%ret->cols]; // Standard matrix multiplication
        }
    }
    free_matrix(&m1);
    free_matrix(&m2);
    return ret;
}

int multiply_test(const matrix *const m1, const matrix *const m2)
{
    if (m1->cols==m2->rows)
    {
        return 1;
    }
    return 0;
}

int add_test(const matrix* const m1, const matrix* m2)
{
    if (m1->cols==m2->cols && m1->rows==m2->rows)
    {
        return 1; 
    }
    return 0;
}

int subtract_test(const matrix* const m1, const matrix* m2)
{
    if (m1->cols==m2->cols && m1->rows==m2->rows)
    {
        return 1;
    }
    return 0;
}


void free_matrix (matrix **m)
{
    if (m && *m)
    {
        if ((*m)->values)
        {
            free((*m)->values);
        }
        free(*m);
        *m=NULL;
    }
}

void print_matrix2 (const matrix *const m)
{
    if (m && m->values)
    {
        printf("%d %d\n",m->rows,m->cols);
        for (int r=0;r<m->rows;r++)
	    {
		    for (int c=0;c<m->cols;c++)
		    {
                if (c==0)
                {
			        printf("%d",m->values[r*m->cols+c]);
                }
                else
                {
                    printf(" %d",m->values[r*m->cols+c]);
                }
                
		    }
		    printf("\n");
        }
    }    
}

char read_operator()
{
    char op;
    if (scanf("%s", &op)==1)
    {
        if (op=='*' || op=='+' || op=='-')
        {
            return op;
        }
    }
    if (scanf("%s", &op)==-1) // no operator, reached end of input
    {  
        return 0;
    }
    return -1; // invalid operator
}

matrix* read_matrix2(void)
{
    matrix *ret=allocate_matrix();
    if (!read_matrix_dim(&(ret->rows),&(ret->cols)))
    {
        free_matrix(&ret);
    }
    if (ret)
    {
        ret->values=my_malloc(ret->rows * ret->cols * sizeof(int));
        if (!read_matrix(ret->rows, ret->cols, (int (*)[ret->cols])ret->values))
        {
            free_matrix(&ret);
        }
    }
    return ret;
}

void print_matrix(int rows, int cols, int matrix[rows][cols])
{
	for (int r=0;r<rows;r++)
	{
		for (int c=0;c<cols;c++)
		{
			printf("%d",matrix[r][c]);
		}
		printf("\n");
	}
}

_Bool read_matrix_dim (int *r, int *c)
{
	return scanf("%d %d",r,c)==2;
}

_Bool read_matrix(int rows, int cols, int matrix[rows][cols])
{
	for (int r=0; r<rows; r++)
	{
		for (int c=0; c<cols; c++)
		{
			if (scanf("%d", &(matrix[r][c]))!=1)
			{
				return 0;
			}
		}
	}
	return 1; 
}