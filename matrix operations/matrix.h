typedef struct matrix
{
    int rows;
    int cols;
    int *values;
} matrix;
void free_matrix (matrix **m);
void print_matrix2 (const matrix *const m);
matrix *read_matrix2(void);
int multiply_test(const matrix *const m1, const matrix *const m2);
int add_test(const matrix* const m1, const matrix* m2);
int subtract_test(const matrix* const m1, const matrix* m2);
matrix* add_matrix (matrix *m1, matrix *m2);
matrix* subtract_matrix (matrix *m1, matrix *m2);
matrix* multiply_matrix(matrix* m1, matrix* m2);
char read_operator();

void print_matrix (int r, int c, int matrix[r][c]);
//_Bool read_matrix_dim (int *r, int *c);
//_Bool read_matrix (int rows, int cols, int matrix[rows][cols]);
