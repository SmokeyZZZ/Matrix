

#ifndef MATRIX
#define MATRIX
#include <stddef.h>

typedef struct {
    size_t row;
    size_t column;
    double* data;
}Matrix;
typedef enum { 
    MATRIX_SUCCESS = 0, 
    MATRIX_ERR_NULL_STRUCT = -1,    // Puntatore alla struct Matrix non valido
    MATRIX_ERR_DIM = -2,            // Dimensioni/Coordinate non valide
    MATRIX_ERR_MEM_ALLOC = -3,      // Fallimento di malloc/calloc
    MATRIX_ERR_UNINITIALIZED = -4   // m->data è NULL (matrice non inizializzata o liberata)
} MatrixStatus;
MatrixStatus matrix_create(Matrix* m ,size_t row,size_t column);
void matrix_free(Matrix* m);
void matrix_print(Matrix *m);
MatrixStatus matrix_set(Matrix *m, size_t row,size_t column, double value);
double matrix_get(const Matrix *m, size_t row,size_t column,MatrixStatus* status);
MatrixStatus matrix_set_identity(Matrix *m);
MatrixStatus matrix_product_by_scalar(Matrix *m,double scalar);
MatrixStatus matrix_add(Matrix *m1,Matrix *m2, Matrix *result);
MatrixStatus matrix_product(const Matrix *m1,const Matrix *m2, Matrix *result); 
#endif